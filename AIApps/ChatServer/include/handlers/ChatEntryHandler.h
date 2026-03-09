#pragma once
#include "../../../../HttpServer/include/router/RouterHandler.h"
#include "../ChatServer.h"

// ChatEntryHandler 处理器类，负责处理聊天入口页面的请求
class ChatEntryHandler : public http::router::RouterHandler
{
public:
    explicit ChatEntryHandler(ChatServer* server) : m_server(server) {}

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ChatServer* m_server; // 指向ChatServer实例的指针，允许处理器访问服务器的资源和功能
    /*
        http::MysqlUtil mysqlUtil_;
        bool init=false;
    */

};