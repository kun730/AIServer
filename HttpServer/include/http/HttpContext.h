#pragma once

#include <muduo/net/TcpServer.h>
#include "HttpRequest.h"

namespace http
{

class HttpContext
{
public:
    // HTTP 请求解析状态枚举
    enum HttpRequestParseState
    {
        kExpectRequestLine, // 解析请求行
        kExpectHeaders, // 解析请求头
        kExpectBody, // 解析请求体
        kGotAll, // 解析完成
    };

    HttpContext() : m_state(kExpectRequestLine) {};

    bool gotAll() const { return m_state == kGotAll; }

    void reset()
    {
        m_state = kExpectRequestLine;
        HttpRequest dummyData;
        m_request.swap(dummyData);
    }

    const HttpRequest& request() const { return m_request; }

    HttpRequest& request() { return m_request; }

    // 解析 HTTP 请求
    bool parseRequest(muduo::net::Buffer* buf, muduo::Timestamp receiveTime);

private:
    // 解析请求行
    bool processRequestLine(const char* begin, const char* end);

private:
    HttpRequestParseState m_state; // 当前解析状态
    HttpRequest m_request; // HTTP 请求对象
};

}
