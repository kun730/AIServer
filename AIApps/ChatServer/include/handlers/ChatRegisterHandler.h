#pragma once
#include "../../../../HttpServer/include/router/RouterHandler.h"
#include "../../../HttpServer/include/utils/MysqlUtil.h"
#include "../ChatServer.h"

// ChatRegisterHandler 处理器类，负责处理用户注册请求
class ChatRegisterHandler : public http::router::RouterHandler
{
public:
    explicit ChatRegisterHandler(ChatServer* server) : m_server(server) {}

    // 重写handle函数，处理注册请求
    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    // 注册用户到数据库
    int insertUser(const std::string& username, const std::string& password);
    // 检查用户名是否已存在
    bool isUserExist(const std::string& username);

private:
    ChatServer*         m_server; // 指向ChatServer实例的指针，允许处理器访问服务器的资源和功能
    http::MysqlUtil     m_mysqlUtil; // MySQL工具对象，负责与数据库交互
};