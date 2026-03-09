#pragma once

#include "../../../../HttpServer/include/router/RouterHandler.h"
#include "../../../HttpServer/include/utils/MysqlUtil.h"
#include"../ChatServer.h"
#include "../../../HttpServer/include/utils/JsonUtil.h"


// ChatLoginHandler 处理器类，负责处理用户登录请求
class ChatLoginHandler : public http::router::RouterHandler
{
public:
    explicit ChatLoginHandler(ChatServer* server) : m_server(server) {}
    // 重写handle函数，处理登录请求
    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    // 查询用户ID的函数，根据用户名和密码查询数据库，返回用户ID，如果查询失败返回-1
    int queryUserId(const std::string& username, const std::string& password);

private:
    ChatServer*         m_server;  // 指向ChatServer实例的指针，允许处理器访问服务器的资源和功能
    http::MysqlUtil     m_mysqlUtil; // MySQL工具对象，负责与数据库交互
};