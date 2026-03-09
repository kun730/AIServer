#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <thread>
#include "DbConnection.h"

namespace http
{
namespace db
{

class DbConnectionPool
{
public:
    // 单例模式，获取全局唯一的数据库连接池实例
    static DbConnectionPool& getInstance() 
    {
        static DbConnectionPool instance;
        return instance;
    }

    // 初始化连接池，创建指定数量的数据库连接
    void init(const std::string& host,
                    const std::string& user,
                    const std::string& password,
                    const std::string& database,
                    size_t poolSize = 10);
    
    // 获取一个数据库连接，等待直到有可用连接
    std::shared_ptr<DbConnection> getConnection();

private:
    // 私有构造函数，禁止外部实例化
    DbConnectionPool();
    // 析构函数，清理连接池资源
    ~DbConnectionPool();
    // 禁止拷贝和赋值
    DbConnectionPool(const DbConnectionPool&) = delete;
    DbConnectionPool& operator=(const DbConnectionPool&) = delete;

    std::shared_ptr<DbConnection> createConnection(); // 创建新的数据库连接

    void checkConnections(); // 添加连接检查方法

private:
    std::string                               m_host; // 数据库主机地址
    std::string                               m_user; // 数据库用户名
    std::string                               m_password; // 数据库密码
    std::string                               m_database; // 数据库名称
    std::queue<std::shared_ptr<DbConnection>> m_connections; // 连接池中的连接队列
    std::mutex                                m_mutex; // 连接池访问的互斥锁
    std::condition_variable                   m_cv; // 连接池的条件变量，用于等待和通知可用连接
    bool                                      m_initialized = false; // 连接池是否已初始化
    std::thread                               m_checkThread; // 添加检查线程
};

} // namespace db
} // namespace http