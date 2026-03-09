#pragma once

#include "SslConfig.h"
#include <openssl/ssl.h>
#include <memory>
#include <muduo/base/noncopyable.h>

namespace ssl 
{
// SSL上下文类，封装了OpenSSL的SSL_CTX结构体，管理SSL连接的上下文
class SslContext : muduo::noncopyable 
{
public:
    explicit SslContext(const SslConfig& config);
    ~SslContext();

    bool initialize();

    // 获取原生的SSL_CTX指针，供底层SSL连接使用
    SSL_CTX* getNativeHandle() { return m_ctx; }

private:
    // 加载证书和私钥
    bool loadCertificates();
    // 设置协议版本和加密套件
    bool setupProtocol();
    // 配置会话管理
    void setupSessionCache();
    // 处理SSL错误，记录日志等
    static void handleSslError(const char* msg);

private:
    SSL_CTX*  m_ctx;    // OpenSSL的SSL_CTX结构体，管理SSL连接的上下文
    SslConfig m_config; // SSL配置对象，包含证书、协议版本、加密套件等配置选项
};

} // namespace ssl