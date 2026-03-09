#pragma once

#include <string>
#include <vector>
#include "SslTypes.h"

namespace ssl 
{
// SSL配置类，封装了SSL连接所需的各种配置选项
class SslConfig {
public:
    SslConfig();
    ~SslConfig() = default;

    // 证书和密钥配置
    void setCertificateFile(const std::string& certFile) { m_certFile = certFile; }
    const std::string& getCertificateFile() const { return m_certFile; }

    void setPrivateKeyFile(const std::string& keyFile) { m_keyFile = keyFile; }
    const std::string& getPrivateKeyFile() const { return m_keyFile; }

    void setCertificateChainFile(const std::string& chainFile) { m_chainFile = chainFile; }
    const std::string& getCertificateChainFile() const { return m_chainFile; }

    // 协议和加密套件配置
    void setProtocolVersion(SSLVersion version) { m_version = version; }
    SSLVersion getProtocolVersion() const { return m_version; }

    void setCipherList(const std::string& cipherList) { m_cipherList = cipherList; }
    const std::string& getCipherList() const { return m_cipherList; }

    // 客户端验证配置
    void setVerifyClient(bool verifyClient) { m_verifyClient = verifyClient; }
    bool getVerifyClient() const { return m_verifyClient; }

    void setVerifyDepth(int verifyDepth) { m_verifyDepth = verifyDepth; }
    int getVerifyDepth() const { return m_verifyDepth; }

    // 会话管理配置
    void setSessionTimeout(int seconds) { m_sessionTimeout = seconds; }
    int getSessionTimeout() const { return m_sessionTimeout; }

    void setSessionCacheSize(long size) { m_sessionCacheSize = size; }
    long getSessionCacheSize() const { return m_sessionCacheSize; }

private:
    std::string     m_certFile; // 证书文件
    std::string     m_keyFile; // 私钥文件
    std::string     m_chainFile; // 证书链文件
    SSLVersion      m_version; // 协议版本
    std::string     m_cipherList; // 加密套件
    bool            m_verifyClient; // 是否验证客户端
    int             m_verifyDepth; // 验证深度
    int             m_sessionTimeout; // 会话超时时间
    long            m_sessionCacheSize; // 会话缓存大小
};

} // namespace ssl
