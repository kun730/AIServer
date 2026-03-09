#pragma once
#include <string>

namespace ssl 
{

// SSL协议版本
enum class SSLVersion 
{
    TLS_1_0, // TLS 1.0 已过时，不推荐使用
    TLS_1_1, // TLS 1.1 已过时，不推荐使用
    TLS_1_2, // TLS 1.2 当前广泛使用的版本，兼容性好
    TLS_1_3  // TLS 1.3 最新的版本，安全性更高，但兼容性较差
};

// SSL错误类型
enum class SSLError 
{
    NONE,         // 无错误
    WANT_READ,    // 需要更多数据进行读取
    WANT_WRITE,   // 需要更多数据进行写入
    ZERO_RETURN,  // SSL连接已关闭
    SYSCALL,      // 系统调用错误
    SSL,          // SSL协议错误
    UNKNOWN       // 未知错误
};

// SSL连接状态
enum class SSLState 
{
    HANDSHAKE,    // 正在进行SSL握手
    ESTABLISHED,  // SSL连接已建立
    SHUTDOWN,     // SSL连接已关闭
    ERROR         // SSL连接出错
};

} // namespace ssl