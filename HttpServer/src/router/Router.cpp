#include "../../include/router/Router.h"
#include <muduo/base/Logging.h>

namespace http
{
namespace router
{

void Router::registerHandler(HttpRequest::Method method, const std::string &path, HandlerPtr handler)
{
    RouteKey key{method, path};
    m_handlers[key] = std::move(handler);
}

void Router::registerCallback(HttpRequest::Method method, const std::string &path, const HandlerCallback &callback)
{
    RouteKey key{method, path};
    m_callbacks[key] = std::move(callback);
}

bool Router::route(const HttpRequest &req, HttpResponse *resp)
{
    RouteKey key{req.getMethod(), req.getPath()};

    // 查找处理器
    auto handlerIt = m_handlers.find(key);
    if (handlerIt != m_handlers.end())
    {
        handlerIt->second->handle(req, resp);
        return true;
    }

    // 查找回调函数
    auto callbackIt = m_callbacks.find(key);
    if (callbackIt != m_callbacks.end())
    {
        callbackIt->second(req, resp);
        return true;
    }

    // 查找动态路由处理器
    for (const auto &[method, pathRegex, handler] : m_regexHandlers)
    {
        std::smatch match;
        std::string pathStr(req.getPath());
        // 如果方法匹配并且动态路由匹配，则执行处理器
        if (method == req.getMethod() && std::regex_match(pathStr, match, pathRegex))
        {
            // Extract path parameters and add them to the request
            HttpRequest newReq(req); // 因为这里需要用这一次所以是可以改的
            extractPathParameters(match, newReq);
            
            handler->handle(newReq, resp);
            return true;
        }
    }

    // 查找动态路由回调函数
    for (const auto &[method, pathRegex, callback] : m_regexCallbacks)
    {
        std::smatch match;
        std::string pathStr(req.getPath());
        // 如果方法匹配并且动态路由匹配，则执行回调函数
        if (method == req.getMethod() && std::regex_match(pathStr, match, pathRegex))
        {
             // Extract path parameters and add them to the request
            HttpRequest newReq(req); // 因为这里需要用这一次所以是可以改的
            extractPathParameters(match, newReq);

            callback(newReq, resp);
            return true;
        }
    }

    return false;
}

} // namespace router
} // namespace http