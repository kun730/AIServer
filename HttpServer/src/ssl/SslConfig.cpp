#include "../../include/ssl/SslConfig.h"

namespace ssl
{
SslConfig::SslConfig()
    : m_version(SSLVersion::TLS_1_2)
    , m_cipherList("HIGH:!aNULL:!MDS")
    , m_verifyClient(false)
    , m_verifyDepth(4)
    , m_sessionTimeout(300)
    , m_sessionCacheSize(20480L)
{
    
}

};