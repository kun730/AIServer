#pragma once

#include "SessionStorage.h"
#include "../http/HttpRequest.h"
#include "../http/HttpResponse.h"
#include <memory>
#include <random>

namespace http
{
namespace session
{
// 会话管理器，负责创建、存储、销毁会话
class SessionManager
{
public:
    explicit SessionManager(std::unique_ptr<SessionStorage> storage);

    // 获取会话，如果不存在则创建新会话
    std::shared_ptr<Session> getSession(const HttpRequest& req, HttpResponse* resp);
    // 销毁会话
    void destroySession(const std::string& sessionId);
    // 清理过期会话
    void cleanExpiredSessions();
    // 更新会话（刷新过期时间）
    void updateSession(std::shared_ptr<Session> session)
    {
        m_storage->save(session);
    }

private:
    // 生成唯一的会话ID
    std::string generateSessionId();
    // 从请求的Cookie中提取会话ID
    std::string getSessionIdFromCookie(const HttpRequest& req);
    // 设置会话ID到响应的Cookie中
    void setSessionCookie(const std::string& sessionId, HttpResponse* resp);

private:
    std::unique_ptr<SessionStorage> m_storage; // 会话存储
    std::mt19937                    m_rng; // 随机数生成器，用于生成会话ID
};

} // namespace session
} // namespace http