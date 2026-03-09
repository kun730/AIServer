#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <chrono>

namespace http
{
namespace session
{

class SessionManager;

class Session : public std::enable_shared_from_this<Session>
{
public:
    Session(const std::string& sessionId, SessionManager* sessionManager, int maxAge = 3600); // 默认1小时过期
    // 获取会话ID
    const std::string& getId() const { return m_sessionId; }
    // 检查会话是否过期
    bool isExpired() const;
    // 刷新会话（重置过期时间）
    void refresh();
    // 设置和获取会话数据
    void setValue(const std::string&key, const std::string&value);
    std::string getValue(const std::string&key) const;
    // 删除会话数据
    void remove(const std::string&key);
    // 清除所有会话数据
    void clear();
    // 设置会话管理器指针，以便在会话过期时通知管理器删除会话
    void setManager(SessionManager* sessionManager) 
    { m_sessionManager = sessionManager; }
    // 获取会话管理器指针
    SessionManager* getManager() const 
    { return m_sessionManager; }

private:
    std::string                                  m_sessionId; // 会话ID
    std::unordered_map<std::string, std::string> m_data; // 会话数据
    std::chrono::system_clock::time_point        m_expiryTime; // 过期时间
    int                                          m_maxAge; // 会话最大存活时间（秒）
    SessionManager*                              m_sessionManager; // 会话管理器指针，用于过期时通知管理器删除会话
};

} // namespace session
} // namespace http