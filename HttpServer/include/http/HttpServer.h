#pragma once 

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <unordered_map>

#include <muduo/net/TcpServer.h>
#include <muduo/net/EventLoop.h>
#include <muduo/base/Logging.h>

#include "HttpContext.h"
#include "HttpRequest.h"
#include "HttpResponse.h"
#include "../router/Router.h"
#include "../session/SessionManager.h"
#include "../middleware/MiddlewareChain.h"
#include "../middleware/cors/CorsMiddleware.h"
#include "../ssl/SslConnection.h"
#include "../ssl/SslContext.h"

class HttpRequest;
class HttpResponse;

namespace http
{

class HttpServer : muduo::noncopyable
{
public:
    using HttpCallback = std::function<void (const http::HttpRequest&, http::HttpResponse*)>;
    
    // 构造函数
    HttpServer(int port,
               const std::string& name,
               bool useSSL = false,
               muduo::net::TcpServer::Option option = muduo::net::TcpServer::kNoReusePort);
    
    void setThreadNum(int numThreads)
    {
        m_server.setThreadNum(numThreads);
    }

    void start();

    muduo::net::EventLoop* getLoop() const 
    { 
        return m_server.getLoop(); 
    }

    void setHttpCallback(const HttpCallback& cb)
    {
        m_httpCallback = cb;
    }

    // 注册静态路由处理器
    void Get(const std::string& path, const HttpCallback& cb)
    {
        m_router.registerCallback(HttpRequest::kGet, path, cb);
    }
    // 注册静态路由处理器
    void Get(const std::string& path, router::Router::HandlerPtr handler)
    {
        m_router.registerHandler(HttpRequest::kGet, path, handler);
    }
    // 注册静态路由处理器
    void Post(const std::string& path, const HttpCallback& cb)
    {
        m_router.registerCallback(HttpRequest::kPost, path, cb);
    }
    // 注册静态路由处理器
    void Post(const std::string& path, router::Router::HandlerPtr handler)
    {
        m_router.registerHandler(HttpRequest::kPost, path, handler);
    }

    // 注册动态路由处理器
    void addRoute(HttpRequest::Method method, const std::string& path, router::Router::HandlerPtr handler)
    {
        m_router.addRegexHandler(method, path, handler);
    }

    // 注册动态路由处理函数
    void addRoute(HttpRequest::Method method, const std::string& path, const router::Router::HandlerCallback& callback)
    {
        m_router.addRegexCallback(method, path, callback);
    }

    // 设置会话管理器
    void setSessionManager(std::unique_ptr<session::SessionManager> manager)
    {
        m_sessionManager = std::move(manager);
    }

    // 获取会话管理器
    session::SessionManager* getSessionManager() const
    {
        return m_sessionManager.get();
    }

    // 添加中间件的方法
    void addMiddleware(std::shared_ptr<middleware::Middleware> middleware) 
    {
        m_middlewareChain.addMiddleware(middleware);
    }

    void enableSSL(bool enable) 
    {
        m_useSSL = enable;
    }

    void setSslConfig(const ssl::SslConfig& config);

private:
    void initialize();

    void onConnection(const muduo::net::TcpConnectionPtr& conn);
    void onMessage(const muduo::net::TcpConnectionPtr& conn,
                   muduo::net::Buffer* buf,
                   muduo::Timestamp receiveTime);
    void onRequest(const muduo::net::TcpConnectionPtr&, const HttpRequest&);

    void handleRequest(const HttpRequest& req, HttpResponse* resp);
    
private:
    muduo::net::InetAddress                      m_listenAddr; // 监听地址
    muduo::net::TcpServer                        m_server; 
    muduo::net::EventLoop                        m_mainLoop; // 主循环
    HttpCallback                                 m_httpCallback; // 回调函数
    router::Router                               m_router; // 路由
    std::unique_ptr<session::SessionManager>     m_sessionManager; // 会话管理器
    middleware::MiddlewareChain                  m_middlewareChain; // 中间件链
    std::unique_ptr<ssl::SslContext>             m_sslCtx; // SSL 上下文
    bool                                         m_useSSL; // 是否使用 SSL   
    // TcpConnectionPtr -> SslConnectionPtr 
    std::map<muduo::net::TcpConnectionPtr, std::unique_ptr<ssl::SslConnection>> m_sslConns;
}; 

} // namespace http