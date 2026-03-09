#include "../../include/utils/db/DbConnection.h"
#include "../../include/utils/db/DbException.h"

namespace http
{
namespace db
{
    DbConnection::DbConnection(const std::string& host,
                                   const std::string& user,
                                   const std::string& password,
                                   const std::string& database)
    : m_host(host), m_user(user), m_password(password), m_database(database)
    {
        try
        {
            // 获取MySQL驱动实例并创建连接
            sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
            m_connection.reset(driver->connect(m_host, m_user, m_password));
            if (m_connection)
            {
                // 设置数据库名称
                m_connection->setSchema(m_database);
                // 设置连接选项以提高性能和稳定性
                m_connection->setClientOption("OPT_RECONNECT", "true");
                m_connection->setClientOption("OPT_CONNECT_TIMEOUT", "10");
                m_connection->setClientOption("multi_statements", "false");
                // 设置字符集为utf8mb4以支持多语言和表情符号
                std::unique_ptr<sql::Statement> stmt(m_connection->createStatement());
                stmt->execute("SET NAMES utf8mb4");

                LOG_INFO << "Database connection established";
            }
        }
        catch (const sql::SQLException& e)
        {
            LOG_ERROR << "Failed to create database connection: " << e.what();
            throw DbException(e.what());
        }
    }

    DbConnection::~DbConnection()
    {
        try
        {
            cleanup();
        }
        catch (...)
        {
            // 析构函数中不抛出异常
        }
        LOG_INFO << "Database connection closed";
    }

    
    bool DbConnection::ping()
    {
        try
        {
            // 通过执行简单的查询来检测连接是否有效
            std::unique_ptr<sql::Statement> stmt(m_connection->createStatement());
            std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery("SELECT 1"));
            return true;
        }
        catch (const sql::SQLException& e)
        {
            LOG_ERROR << "Ping failed: " << e.what();
            return false;
        }
    }

    bool DbConnection::isValid()
    {
        try
        {
            if (!m_connection) return false;
            std::unique_ptr<sql::Statement> stmt(m_connection->createStatement());
            stmt->execute("SELECT 1");
            return true;
        }
        catch (const sql::SQLException& e)
        {
            LOG_ERROR << "Connection is not valid: " << e.what();
            return false;
        }
    }

    void DbConnection::reconnect()
    {
        try
        {
            if (m_connection)
            {
                m_connection->reconnect();
            }
            else
            {
                // 如果连接对象不存在，尝试重新创建连接
                sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
                m_connection.reset(driver->connect(m_host, m_user, m_password));
                m_connection->setSchema(m_database);
            }
        }
        catch (const sql::SQLException& e)
        {
            LOG_ERROR << "Reconnect failed: " << e.what();
            throw DbException(e.what());
        }
    }

    void DbConnection::cleanup()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        try
        {
            if (m_connection)
            {
                // 在关闭连接之前，确保所有未提交的事务都被回滚，以避免数据不一致
                if(!m_connection->getAutoCommit())
                {
                    m_connection->rollback(); // 回滚未提交的事务
                    m_connection->setAutoCommit(true); // 恢复自动提交模式
                }

                std::unique_ptr<sql::Statement> stmt(m_connection->createStatement());
                while (stmt->getMoreResults())
                {
                    auto result = stmt->getResultSet();
                    while (result && result->next())
                    {
                        // 处理所有结果集，确保连接干净地关闭
                    }
                }
            }
        }
        catch (const sql::SQLException& e)
        {
            LOG_WARN << "Error cleaning up connection: " << e.what();
            try
            {
                reconnect();
            }
            catch(...)
            {
                // 忽略重连失败的异常，连接将被析构器清理
            }
        }
    }

} // namespace db
} // namespace http