#pragma once

#include "../../../HttpServer/include/router/RouterHandler.h"
#include "../ChatServer.h"

// AIMenuHandler 处理器类，负责处理获取AI菜单的请求
class AIMenuHandler : public http::router::RouterHandler
{
public:
    explicit AIMenuHandler(ChatServer* server) : m_server(server) {}
    
    // 重写handle函数，处理获取AI菜单的请求
    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ChatServer* m_server; // 指向ChatServer实例的指针，允许处理器访问服务器的资源和功能
};