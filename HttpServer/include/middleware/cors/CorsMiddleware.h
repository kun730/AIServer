#pragma once

#include "MiddlewareChain.h"
#include "CorsConfig.h"

namespace http
{
namespace middleware
{
// CORS中间件类
class CorsMiddleware : public Middleware
{
public:
    // 构造函数，接受CORS配置
    explicit CorsMiddleware(const CorsConfig& config = CorsConfig::defaultConfig());
    // 请求前处理，添加CORS相关的响应头
    void before(HttpRequest& request) override;
    // 响应后处理，处理预检请求
    void after(HttpResponse& response) override;

    // 辅助函数：将字符串列表连接成一个字符串，使用指定的分隔符
    std::string join(const std::vector<std::string>& strings, const std::string& delimiter);

private:
    // 检查请求的Origin是否在允许的列表中
    bool isOriginAllowed(const std::string& origin) const;
    // 处理预检请求，设置相应的CORS响应头
    void handlePreflightRequest(const HttpRequest& request, HttpResponse& response);
    // 添加CORS相关的响应头
    void addCorsHeaders(HttpResponse& response, const std::string& origin);

private:
    CorsConfig m_config; // CORS配置
};

} // namespace middleware
} // namespace http