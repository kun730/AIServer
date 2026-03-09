#pragma once

#include <memory>
#include <string>
#include <mutex>
#include <type_traits>
#include <cppconn/connection.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <mysql_driver.h>
#include <mysql/mysql.h>
#include <muduo/base/Logging.h>

#include "DbException.h"

namespace http
{
namespace db
{
// 数据库连接类，管理单个数据库连接，封装了MySQL连接和基本的查询执行功能
class DbConnection
{
public:
    DbConnection(const std::string& host,
                 const std::string& user,
                 const std::string& password,
                 const std::string& database);
    ~DbConnection();
    // 禁止拷贝
    DbConnection(const DbConnection&) = delete;
    DbConnection& operator=(const DbConnection&) = delete;
    
    // 执行查询，返回结果集
    template<typename... Args>
    sql::ResultSet* executeQuery(const std::string& sql, Args... args)
    {
        // 设置连接锁，确保线程安全
        std::lock_guard<std::mutex> lock(m_mutex);
        try
        {
            // 直接创建新的预处理语句，不使用缓存
            std::unique_ptr<sql::PreparedStatement> stmt(m_connection->prepareStatement(sql));
            bindParams(stmt.get(), 1, std::forward<Args>(args)...);
            return stmt->executeQuery();
        }
        catch(const sql::SQLException& e)
        {
            LOG_ERROR << "Query failed: " << e.what() << ", SQL: " << sql;
            throw DbException(e.what());
        }   
    }
    // 执行更新，返回受影响的行数
    template<typename... Args>
    int executeUpdate(const std::string& sql, Args... args)
    {
        // 设置连接锁，确保线程安全
        std::lock_guard<std::mutex> lock(m_mutex);
        try
        {
            // 直接创建新的预处理语句，不使用缓存
            std::unique_ptr<sql::PreparedStatement> stmt(m_connection->prepareStatement(sql));
            bindParams(stmt.get(), 1, std::forward<Args>(args)...);
            return stmt->executeUpdate();
        }
        catch(const sql::SQLException& e)
        {
            LOG_ERROR << "Update failed: " << e.what() << ", SQL: " << sql;
            throw DbException(e.what());
        }   
    }

    bool ping(); // 检测连接是否有效
    bool isValid(); 
    void reconnect(); // 重新连接数据库
    void cleanup();

private:
    // 递归绑定参数的终止条件
    void bindParams(sql::PreparedStatement*, int) {}

    // 递归绑定参数，支持任意数量的参数
    // NOTE: std::to_string does not accept std::string, so we explicitly disable
    // this template for std::string and provide an overload below.
    template<
        typename T,
        typename... Args,
        typename = std::enable_if_t<!std::is_same_v<std::decay_t<T>, std::string>>
    >
    void bindParams(sql::PreparedStatement* stmt, int index, T&& value, Args&&... args)
    {
        stmt->setString(index, std::to_string(std::forward<T>(value)));
        bindParams(stmt, index + 1, std::forward<Args>(args)...);
    }

    // 特化版本，处理std::string参数
    template<typename... Args>
    void bindParams(sql::PreparedStatement* stmt, int index, const std::string& value, Args&&... args)
    {
        stmt->setString(index, value);
        bindParams(stmt, index + 1, std::forward<Args>(args)...);
    }

private:
        std::shared_ptr<sql::Connection> m_connection; // 数据库连接对象
        std::mutex m_mutex; // 连接池访问的互斥锁
        std::string m_host; // 数据库主机地址
        std::string m_user; // 数据库用户名
        std::string m_password; // 数据库密码
        std::string m_database; // 数据库名称
};

} // namespace db
} // namespace http