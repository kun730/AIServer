#pragma once
#include <chrono>
#include <random>
#include <cstdlib>
#include <ctime>
#include <string>

// AISessionIdGenerator类，负责生成唯一的会话ID
class AISessionIdGenerator {
public:
    AISessionIdGenerator() {
        // 使用当前时间戳作为随机数生成器的种子，确保每次运行时生成不同的ID
        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }
    // 生成一个随机的会话ID，长度为32个字符，包含字母和数字
    std::string generate();
};
