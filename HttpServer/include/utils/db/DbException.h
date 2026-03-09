#pragma once
#include <stdexcept>
#include <string>

namespace http {
    namespace db {
        // 数据库异常类，封装了数据库操作中可能出现的错误
        class DbException : public std::runtime_error
        {
        public:
            // 构造函数，接受错误消息
            explicit DbException(const std::string& message)
                : std::runtime_error(message) {}

            explicit DbException(const char* message)
                : std::runtime_error(message) {}
        };

    } // namespace db
} // namespace http
