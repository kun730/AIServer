#pragma once

#include "../../../../HttpServer/include/router/RouterHandler.h"
#include "../../../HttpServer/include/utils/MysqlUtil.h"
#include "../ChatServer.h"

// ChatHandler 处理器类，负责处理聊天页面的请求
class ChatHandler : public http::router::RouterHandler
{
public:
    explicit ChatHandler(ChatServer* server) : m_server(server) {}

    // 重写handle函数，处理聊天页面的请求
    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ChatServer* m_server; // 指向ChatServer实例的指针，允许处理器访问服务器的资源和功能
    http::MysqlUtil m_mysqlUtil; // MySQL工具对象，用于数据库操作
};