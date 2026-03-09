#pragma once
#include "../../../../HttpServer/include/router/RouterHandler.h"
#include "../ChatServer.h"
#include "../../../HttpServer/include/utils/JsonUtil.h"

// ChatLogoutHandler 处理器类，负责处理用户登出请求
class ChatLogoutHandler : public http::router::RouterHandler
{
public:
    explicit ChatLogoutHandler(ChatServer* server) : m_server(server) {}
    // 重写handle函数，处理登出请求
    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ChatServer* m_server; // 指向ChatServer实例的指针，允许处理器访问服务器的资源和功能
};