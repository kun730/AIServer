#pragma once

#include "../../include/http/HttpRequest.h"
#include "../../include/http/HttpResponse.h"

namespace http
{
namespace middleware
{
// 中间件基类
class Middleware {
public:
    virtual ~Middleware() = default;

    // 请求前处理
    virtual void before(HttpRequest& request) = 0;
    // 响应后处理
    virtual void after(HttpResponse& response) = 0;

    // 设置下一个中间件
    void setNext(std::shared_ptr<Middleware> next) 
    {
        m_nextMiddleware = next;
    }

private:
    std::shared_ptr<Middleware> m_nextMiddleware;
};

} // namespace middleware
} // namespace http

