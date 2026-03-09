#pragma once
#include "Session.h"
#include <memory>

namespace http
{
namespace session
{
// 会话存储接口，定义会话数据的持久化方法
class SessionStorage
{
public:
    virtual ~SessionStorage() = default;
    // 保存会话数据
    virtual void save(std::shared_ptr<Session> session) = 0;
    // 加载会话数据
    virtual std::shared_ptr<Session> load(const std::string& sessionId) = 0;
    // 删除会话数据
    virtual void remove(const std::string& sessionId) = 0;
};

// 基于内存的会话存储实现
class MemorySessionStorage : public SessionStorage
{
public:
    // 实现SessionStorage接口
    void save(std::shared_ptr<Session> session) override;
    std::shared_ptr<Session> load(const std::string& sessionId) override;
    void remove(const std::string& sessionId) override;

private:
    std::unordered_map<std::string, std::shared_ptr<Session>> m_sessions; // 会话ID -> 会话对象
};

} // namespace session
} // namespace http