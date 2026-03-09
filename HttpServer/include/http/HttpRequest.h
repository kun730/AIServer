#pragma once

#include<map>
#include<string>
#include<unordered_map>

#include<muduo/base/Timestamp.h>

namespace http
{

class HttpRequest
{
public:
    // HTTP 请求方法枚举
    enum Method
    {
        kInvalid, kGet, kPost, kHead, kPut, kDelete, kOptions 
    };

    HttpRequest() : m_method(kInvalid), m_version("Unknown") {}

    // 设置接受时间
    void setReceiveTime(muduo::Timestamp receiveTime);
    // 获取接受时间
    muduo::Timestamp getReceiveTime() const { return m_receiveTime; }

    // 设置HTTP请求方法
    bool setMethod(const char* start, const char* end);
    // 获取HTTP请求方法
    Method getMethod() const { return m_method; }

    // 设置请求路径
    void setPath(const char* start, const char* end);
    // 获取请求路径
    std::string getPath() const { return m_path; }

    // 设置路径参数
    void setPathParameters(const std::string& key, const std::string& value);
    // 获取路径参数
    std::string getPathParameters(const std::string& key) const;

    // 设置查询参数
    void setQueryParameters(const char* start, const char* end);
    // 获取查询参数
    std::string getQueryParameters(const std::string& key) const;

    // 设置HTTP版本
    void setVersion(std::string version) { m_version = std::move(version); }
    // 获取HTTP版本
    std::string getVersion() const { return m_version; }

    // 添加HTTP请求头
    void addHeader(const char* start, const char* colon, const char* end);
    // 获取HTTP请求头
    std::string getHeader(const std::string& field) const;

    // 获取所有HTTP请求头
    const std::map<std::string, std::string>& headers() const { return m_headers; }

    // 设置请求体
    void setBody(const std::string& body) { m_content = body; }
    // 设置请求体
    void setBody(const char* start, const char* end) 
    { 
        if (end >= start) 
        {
            m_content.assign(start, end - start); 
        }
    }
    // 获取请求体
    std::string getBody() const { return m_content; }

    // 设置请求体长度
    void setContentLength(uint64_t length)
    { m_contentLength = length; }
    // 获取请求体长度
    uint64_t contentLength() const
    { return m_contentLength; }

    // 交换操作
    void swap(HttpRequest& that);


private:
    Method                                       m_method; // 请求方法
    std::string                                  m_version; // HTTP版本
    std::string                                  m_path; // 请求路径
    std::unordered_map<std::string, std::string> m_pathParameters; // 路径参数
    std::unordered_map<std::string, std::string> m_queryParameters; // 查询参数
    muduo::Timestamp                             m_receiveTime; // 接受时间
    std::map<std::string, std::string>           m_headers; // 请求头
    std::string                                  m_content; // 请求体
    uint64_t                                     m_contentLength {0}; // 请求体长度
};
} // namespace http