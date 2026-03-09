#pragma once

#include <memory>
#include <vector>

#include "../../include/middleware/Middleware.h"

namespace http
{
namespace middleware
{
// 中间件链类
class MiddlewareChain
{
public:
    // 添加中间件到链中
    void addMiddleware(std::shared_ptr<Middleware> middleware);
    // 处理请求前的中间件链
    void processBefore(HttpRequest& request);
    // 处理响应后的中间件链
    void processAfter(HttpResponse& response);

private:
    std::vector<std::shared_ptr<Middleware>> m_middlewares;
};

} // namespace middleware
} // namespace http