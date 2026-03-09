#pragma once

#include <muduo/net/TcpServer.h>

namespace http
{

class HttpResponse 
{
public:
    enum HttpStatusCode
    {
        kUnknown,
        k200Ok = 200,
        k204NoContent = 204,
        k301MovedPermanently = 301,
        k400BadRequest = 400,
        k401Unauthorized = 401,
        k403Forbidden = 403,
        k404NotFound = 404,
        k409Conflict = 409,
        k500InternalServerError = 500,
    };

    HttpResponse(bool close = true)
        : m_statusCode(kUnknown)
        , m_closeConnection(close)
    {}

    // 设置HTTP版本
    void setVersion(std::string version)
    { m_httpVersion = version; }
    
    // 设置HTTP状态码
    void setStatusCode(HttpStatusCode code)
    { m_statusCode = code; }
    // 获取HTTP状态码
    HttpStatusCode getStatusCode() const
    { return m_statusCode; }

    // 设置HTTP状态消息
    void setStatusMessage(const std::string message)
    { m_statusMessage = message; }
    
    // 设置是否关闭连接
    void setCloseConnection(bool on)
    { m_closeConnection = on; }
    // 获取是否关闭连接
    bool closeConnection() const
    { return m_closeConnection; }
    
    // 设置Content-Type响应头
    void setContentType(const std::string& contentType)
    { addHeader("Content-Type", contentType); }
    // 设置Content-Length响应头
    void setContentLength(uint64_t length)
    { addHeader("Content-Length", std::to_string(length)); }

    // 添加响应头
    void addHeader(const std::string& key, const std::string& value)
    { m_headers[key] = value; }
    // 设置响应体内容
    void setBody(const std::string& body)
    { 
        m_body = body;
        // m_body += "\0";
    }
    
    // 设置状态行
    void setStatusLine(const std::string& version,
                         HttpStatusCode statusCode,
                         const std::string& statusMessage); 
    
    // 设置错误响应头
    void setErrorHeader(){}
    // 将HTTP响应内容写入输出缓冲区    
    void appendToBuffer(muduo::net::Buffer* outputBuf) const;
private:
    std::string                        m_httpVersion; // HTTP 版本号
    HttpStatusCode                     m_statusCode; // HTTP 状态码
    std::string                        m_statusMessage; // HTTP 状态消息
    bool                               m_closeConnection; // 是否关闭连接
    std::map<std::string, std::string> m_headers; // HTTP 响应头
    std::string                        m_body; // 响应体内容
    bool                               m_isFile; // 是否为文件响应
};

} // namespace http