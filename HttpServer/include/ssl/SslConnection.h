#pragma once
#include "SslContext.h"
#include <muduo/net/TcpConnection.h>
#include <muduo/net/Buffer.h>
#include <muduo/base/noncopyable.h>
#include <openssl/ssl.h>
#include <memory>

namespace ssl 
{

// 添加消息回调函数类型定义
using MessageCallback = std::function<void(const std::shared_ptr<muduo::net::TcpConnection>&,
                                         muduo::net::Buffer*,
                                         muduo::Timestamp)>;

class SslConnection : muduo::noncopyable 
{
public:
    using TcpConnectionPtr = std::shared_ptr<muduo::net::TcpConnection>;
    using BufferPtr = muduo::net::Buffer*;
    
    SslConnection(const TcpConnectionPtr& conn, SslContext* ctx);
    ~SslConnection();

    // 启动SSL握手
    void startHandshake();
    // 发送加密数据
    void send(const void* data, size_t len);
    // 处理读取到的数据
    void onRead(const TcpConnectionPtr& conn, BufferPtr buf, muduo::Timestamp time);
    // 检查SSL握手是否完成
    bool isHandshakeCompleted() const { return m_state == SSLState::ESTABLISHED; }
    // 获取解密后的数据缓冲区
    muduo::net::Buffer* getDecryptedBuffer() { return &m_decryptedBuffer; }

    // BIO回调函数，用于SSL与网络之间的数据传输
    static int bioWrite(BIO* bio, const char* data, int len);
    static int bioRead(BIO* bio, char* data, int len);
    static long bioCtrl(BIO* bio, int cmd, long num, void* ptr);

    // 设置消息回调函数
    void setMessageCallback(const MessageCallback& cb) { m_messageCallback = cb; }

private:
    // 处理SSL握手和数据传输
    void handleHandshake();
    // 处理SSL读写事件
    void onEncrypted(const char* data, size_t len);
    // 处理解密后的数据
    void onDecrypted(const char* data, size_t len);
    // 获取SSL错误信息
    SSLError getLastError(int ret);
    // 处理SSL错误，记录日志等
    void handleError(SSLError error);

private:
    SSL*                m_ssl;              // SSL连接对象
    SslContext*         m_ctx;              // SSL上下文
    TcpConnectionPtr    m_conn;             // 底层TCP连接
    SSLState            m_state;            // SSL连接状态
    BIO*                m_readBio;          // 网络数据 -> SSL
    BIO*                m_writeBio;         // SSL -> 网络数据
    muduo::net::Buffer  m_readBuffer;       // 读缓冲区
    muduo::net::Buffer  m_writeBuffer;      // 写缓冲区
    muduo::net::Buffer  m_decryptedBuffer;  // 解密后的数据缓冲区
    MessageCallback     m_messageCallback;  // 消息回调
};

} // namespace ssl