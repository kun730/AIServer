#include "../../include/http/HttpRequest.h"

namespace http
{
    void HttpRequest::setReceiveTime(muduo::Timestamp receiveTime) 
    {
        m_receiveTime = receiveTime;
    }

    bool HttpRequest::setMethod(const char *start, const char *end) 
    {
        assert(m_method == kInvalid);
        std::string method(start, end); // [start, end)
        if (method == "GET")
        {
            m_method = kGet;
        }
        else if (method == "POST")
        {
            m_method = kPost;
        }
        else if (method == "HEAD")
        {
            m_method = kHead;
        }
        else if (method == "PUT")
        {
            m_method = kPut;
        }
        else if (method == "DELETE")
        {
            m_method = kDelete;
        }
        else if (method == "OPTIONS")
        {
            m_method = kOptions;
        } 
        else
        {
            m_method = kInvalid;
        }
        return m_method != kInvalid;
    }

    void HttpRequest::setPath(const char *start, const char *end)
    {
        m_path.assign(start, end);
    }

    void HttpRequest::setPathParameters(const std::string& key, const std::string& value)
    {
        m_pathParameters[key] = value;
    }

    std::string HttpRequest::getPathParameters(const std::string& key) const
    {
        auto it = m_pathParameters.find(key);
        if (it != m_pathParameters.end())
        {
            return it->second;
        }
        return "";
    }

    // 这是从问号后面分割参数
    void HttpRequest::setQueryParameters(const char* start, const char* end)
    {
        std::string argumentStr(start, end);
        std::string::size_type pos = 0;
        std::string::size_type prev = 0;

        // 按 & 分割多个参数
        while ((pos = argumentStr.find('&', prev)) != std::string::npos)
        {
            std::string pair = argumentStr.substr(prev, pos - prev);
            std::string::size_type equalPos = pair.find('=');

            if (equalPos != std::string::npos)
            {
                std::string key = pair.substr(0, equalPos);
                std::string value = pair.substr(equalPos + 1);
                m_queryParameters[key] = value;
            }

            prev = pos + 1;
        }

        // 处理最后一个参数
        std::string lastPair = argumentStr.substr(prev);
        std::string::size_type equalPos = lastPair.find('=');
        if (equalPos != std::string::npos)
        {
            std::string key = lastPair.substr(0, equalPos);
            std::string value = lastPair.substr(equalPos + 1);
            m_queryParameters[key] = value;
        }
    }

    std::string HttpRequest::getQueryParameters(const std::string& key) const
    {
        auto it = m_queryParameters.find(key);
        if (it != m_queryParameters.end())
        {
            return it->second;
        }
        return "";
    }

    void HttpRequest::addHeader(const char* start, const char* colon, const char* end)
    {
        std::string field(start, colon);
        ++colon; // 跳过冒号
        while (colon < end && isspace(*colon))
        {
            ++colon; // 跳过空格
        }
        std::string value(colon, end);
        while (!value.empty() && isspace(value[value.size() - 1]))
        {
            value.pop_back(); // 去掉尾部空格
        }
        m_headers[field] = value;
    }

    std::string HttpRequest::getHeader(const std::string& field) const
    {
        auto it = m_headers.find(field);
        if (it != m_headers.end())
        {
            return it->second;
        }
        return std::string();
    }

    void HttpRequest::swap(HttpRequest& that)
    {
        std::swap(m_method, that.m_method);
        std::swap(m_version, that.m_version);
        std::swap(m_path, that.m_path);
        std::swap(m_receiveTime, that.m_receiveTime);
        m_headers.swap(that.m_headers);
        std::swap(m_content, that.m_content);
        std::swap(m_contentLength, that.m_contentLength);
    }
}  // namespace http