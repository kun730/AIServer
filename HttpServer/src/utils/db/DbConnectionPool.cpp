#include "../../../include/utils/db/DbConnectionPool.h"
#include "../../../include/utils/db/DbException.h"
#include <muduo/base/Logging.h>

namespace http 
{
namespace db 
{

void DbConnectionPool::init(const std::string& host,
                          const std::string& user,
                          const std::string& password,
                          const std::string& database,
                          size_t poolSize) 
{
    // 连接池会被多个线程访问，所以操作其成员变量时需要加锁
    std::lock_guard<std::mutex> lock(m_mutex);
    // 确保只初始化一次
    if (m_initialized) 
    {
        return;
    }

    m_host = host;
    m_user = user;
    m_password = password;
    m_database = database;

    // 创建连接
    for (size_t i = 0; i < poolSize; ++i) 
    {
        m_connections.push(createConnection());
    }

    m_initialized = true;
    LOG_INFO << "Database connection pool initialized with " << poolSize << " connections";
}

DbConnectionPool::DbConnectionPool() 
{
    // 构造函数中不启动检查线程，等待init()被调用后再启动
    m_checkThread = std::thread(&DbConnectionPool::checkConnections, this);
    // 分离线程，使其在后台运行，不阻止程序退出
    m_checkThread.detach();
}

DbConnectionPool::~DbConnectionPool() 
{
    // 连接池析构时清理所有连接
    std::lock_guard<std::mutex> lock(m_mutex);
    while (!m_connections.empty()) 
    {
        m_connections.pop();
    }
    LOG_INFO << "Database connection pool destroyed";
}

// 获取一个数据库连接，等待直到有可用连接
std::shared_ptr<DbConnection> DbConnectionPool::getConnection() 
{
    std::shared_ptr<DbConnection> conn;
    {
        // 获取连接池锁，确保线程安全地访问连接队列
        std::unique_lock<std::mutex> lock(m_mutex);
        
        while (m_connections.empty()) 
        {
            if (!m_initialized) 
            {
                throw DbException("Connection pool not initialized");
            }
            LOG_INFO << "Waiting for available connection...";
            // 等待条件变量通知有可用连接
            m_cv.wait(lock);
        }
        
        conn = m_connections.front();
        m_connections.pop();
    } // 释放锁
    
    try 
    {
        // 在锁外检查连接
        if (!conn->ping()) 
        {
            LOG_WARN << "Connection lost, attempting to reconnect...";
            conn->reconnect();
        }
        // 返回一个shared_ptr，使用自定义删除器将连接放回池中
        return std::shared_ptr<DbConnection>(conn.get(), 
            [this, conn](DbConnection*) {
                std::lock_guard<std::mutex> lock(m_mutex);
                m_connections.push(conn);
                m_cv.notify_one();
            });
    } 
    catch (const std::exception& e) 
    {
        LOG_ERROR << "Failed to get connection: " << e.what();
        {
            // 在锁内将连接放回池中，以确保连接池状态的一致性
            std::lock_guard<std::mutex> lock(m_mutex);
            m_connections.push(conn);
            // 通知等待的线程有可用连接
            m_cv.notify_one();
        }
        throw;
    }
}

std::shared_ptr<DbConnection> DbConnectionPool::createConnection() 
{
    return std::make_shared<DbConnection>(m_host, m_user, m_password, m_database);
}

// 连接检查线程函数，定期检查连接池中的连接是否有效，并尝试重新连接
void DbConnectionPool::checkConnections() 
{
    while (true) 
    {
        try 
        {
            std::vector<std::shared_ptr<DbConnection>> connsToCheck;
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                if (m_connections.empty()) 
                {
                    // 如果连接池为空，等待一段时间后再检查
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    continue;
                }
                
                auto temp = m_connections;
                while (!temp.empty()) 
                {
                    connsToCheck.push_back(temp.front());
                    temp.pop();
                }
            }
            
            // 在锁外检查连接
            for (auto& conn : connsToCheck) 
            {
                if (!conn->ping()) 
                {
                    try 
                    {
                        conn->reconnect();
                    } 
                    catch (const std::exception& e) 
                    {
                        LOG_ERROR << "Failed to reconnect: " << e.what();
                    }
                }
            }
            
            std::this_thread::sleep_for(std::chrono::seconds(60));
        } 
        catch (const std::exception& e) 
        {
            LOG_ERROR << "Error in check thread: " << e.what();
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }
}

} // namespace db
} // namespace http