#include "../../include/http/HttpContext.h"

using namespace muduo;
using namespace muduo::net;

namespace http
{
    // 将报文解析出来将关键信息封装到HttpRequest对象里面去
    bool HttpContext::parseRequest(Buffer* buf, Timestamp receiveTime)
    {
        bool ok = true; // 解析每行请求格式是否正确
        bool hasMore = true;
        while (hasMore)
        {
            if (m_state == kExpectRequestLine)
            {
                // 在缓冲区（Buffer 对象）中查找回车换行符 "\r\n" 的位置
                const char *crlf = buf->findCRLF(); // 注意这个返回值边界可能有错
                if (crlf)
                {
                    ok = processRequestLine(buf->peek(), crlf);
                    if (ok)
                    {
                        m_request.setReceiveTime(receiveTime);
                        buf->retrieveUntil(crlf + 2); // 跳过 "\r\n"
                        m_state = kExpectHeaders;
                    }
                    else
                    {
                        hasMore = false;
                    }
                }
                else
                {
                    hasMore = false;
                }
            }
            else if (m_state == kExpectHeaders)
            {
                const char *crlf = buf->findCRLF();
                if (crlf)
                {
                    const char *colon = std::find(buf->peek(), crlf, ':');
                    if (colon != crlf)
                    {
                        m_request.addHeader(buf->peek(), colon, crlf);
                    }
                    else if (colon == buf->peek()) // 说明这一行是空行，表示请求头结束
                    {
                        // 根据请求方法和Content-Length判断是否需要继续读取body
                        if (m_request.getMethod() == HttpRequest::kPost ||
                            m_request.getMethod() == HttpRequest::kPut)
                        {
                            std::string contentLength = m_request.getHeader("Content-Length");
                            if (!contentLength.empty()) 
                            {
                                m_request.setContentLength(std::stoi(contentLength));
                                if (m_request.contentLength() > 0) {
                                    m_state = kExpectBody;
                                }
                                else {
                                    m_state = kGotAll;
                                    hasMore = false;
                                }
                            }
                            else
                            {
                                // POST/PUT 请求没有 Content-Length，是HTTP语法错误
                                ok = false;
                                hasMore = false;
                            }
                        }
                        else
                        {
                            // GET/HEAD/DELETE 等方法直接完成（没有请求体）
                            m_state = kGotAll;
                            hasMore = false;
                        }
                    }
                    else
                    {
                        // 没有找到冒号，说明请求头格式不正确
                        ok = false;
                        hasMore = false;
                    }
                    buf->retrieveUntil(crlf + 2); // 跳过 "\r\n"
                }
                else
                {
                    hasMore = false;
                }
            }
            else if (m_state == kExpectBody)
            {
                // 检查缓冲区中是否有足够的数据
                if (buf->readableBytes() >= m_request.contentLength())
                {
                    // 只读取 Content-Length 指定的长度
                    std::string body(buf->peek(), buf->peek() + m_request.contentLength());
                    m_request.setBody(body);

                    // 准确移动读指针 从缓冲区中移除已处理的消息体数据
                    buf->retrieve(m_request.contentLength());

                    m_state = kGotAll;
                    hasMore = false;
                }
                else
                {
                    hasMore = false; // 数据不完整，等待更多数据
                    return true;
                }
            }
        }
        return ok; // ok为false代表报文语法解析错误
    }

    bool HttpContext::processRequestLine(const char* begin, const char* end)
    {
        bool succeed = false;
        const char* start = begin;
        const char* space = std::find(start, end, ' ');
        if (space != end && m_request.setMethod(start, space))
        {
            const char* argumentStart = std::find(start, space, '?');
            if (argumentStart != space) // 请求带参数
            {
                m_request.setPath(start, argumentStart);
                m_request.setQueryParameters(argumentStart + 1, space);
            }
            else // 请求不带参数
            {
                m_request.setPath(start, space);
            }

            start = space + 1;
            succeed = ((end - start == 8) && std::equal(start, end - 1, "HTTP/1."));
            if (succeed) 
            {
                if (*(end - 1) == '1')
                {
                    m_request.setVersion("HTTP/1.1");
                }
                else if (*(end - 1) == '0')
                {
                    m_request.setVersion("HTTP/1.0");
                }
                else
                {
                    succeed = false;
                }
            }
        }
        return succeed;
    }

} // namespace http
