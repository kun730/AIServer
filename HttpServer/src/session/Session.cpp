#include "../include/session/Session.h"
#include "../include/session/SessionManager.h"

namespace http
{
namespace session
{

Session::Session(const std::string& sessionId, SessionManager* sessionManager, int maxAge)
    : m_sessionId(sessionId)
    , m_maxAge(maxAge)
    , m_sessionManager(sessionManager)
{
    refresh(); // 初始化时设置过期时间
}

// 检查会话是否已过期
bool Session::isExpired() const
{
    return std::chrono::system_clock::now() > m_expiryTime;
}

// 刷新会话的过期时间
void Session::refresh()
{
    m_expiryTime = std::chrono::system_clock::now() + std::chrono::seconds(m_maxAge);
}

// 设置会话数据
void Session::setValue(const std::string& key, const std::string& value)
{
    m_data[key] = value;
    // 如果设置了manager，自动保存更改
    if (m_sessionManager)
    {
        m_sessionManager->updateSession(shared_from_this());
    }
}

// 获取会话数据
std::string Session::getValue(const std::string& key) const
{
    auto it = m_data.find(key);
    return it != m_data.end() ? it->second : std::string();
}

// 删除会话数据
void Session::remove(const std::string& key)
{
    m_data.erase(key);
}

// 清空会话数据
void Session::clear()
{
    m_data.clear();
}

} // namespace session
} // namespace http