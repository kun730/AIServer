#pragma once

#include <fstream>
#include <string>
#include <vector>

#include <muduo/base/Logging.h>

// FileUtil类，负责文件操作，如读取文件内容、获取文件大小等
class FileUtil
{
public:
    FileUtil(std::string filePath)
        : m_filePath(filePath)
        , m_file(filePath, std::ios::binary) // 打开文件，二进制模式
    {}

    ~FileUtil()
    {
        m_file.close();
    }

    // 判断是否是有效路径
    bool isValid() const
    { return m_file.is_open(); }
    
    // 重置打开默认文件
    void resetDefaultFile()
    {
        m_file.close();
        m_file.open("/Gomoku/GomokuServer/resource/NotFound.html", std::ios::binary);
    }

    uint64_t size()
    {
        m_file.seekg(0, std::ios::end); // 定位到文件末尾
        uint64_t fileSize = m_file.tellg();
        m_file.seekg(0, std::ios::beg); // 返回到文件开头
        return fileSize;
    }
    // 读取文件内容到缓冲区
    void readFile(std::vector<char>& buffer)
    {
        if (m_file.read(buffer.data(), size()))
        {
            LOG_INFO << "File content load into memory (" << size() << " bytes)";
        }    
        else
        {
            LOG_ERROR << "File read failed";
        }
    }

private:
    std::string     m_filePath;
    std::ifstream   m_file;
};