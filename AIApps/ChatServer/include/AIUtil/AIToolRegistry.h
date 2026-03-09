#pragma once
#include <string>
#include <unordered_map>
#include <functional>
#include <stdexcept>
#include <iostream>
#include <ctime>
#include <curl/curl.h>
#include "../../../../HttpServer/include/utils/JsonUtil.h"

// AIToolRegistry类，负责注册和调用工具函数
class AIToolRegistry {
public:
    // 定义工具函数类型，接受JSON参数并返回JSON结果
    using ToolFunc = std::function<json(const json&)>;

    AIToolRegistry();
    
    // 注册工具函数，name为工具名称，func为工具实现
    void registerTool(const std::string& name, ToolFunc func);
    // 调用工具函数，name为工具名称，args为工具参数，返回工具执行结果
    json invoke(const std::string& name, const json& args) const;
    // 检查是否注册了指定名称的工具
    bool hasTool(const std::string& name) const;

private:
    std::unordered_map<std::string, ToolFunc> m_tools; // 工具函数映射，键为工具名称，值为工具函数

    // CURL回调函数，用于接收工具函数执行的HTTP响应数据
    static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* output);
    // 示例工具函数：获取天气，参数为 {"city": "城市名称"}
    static json getWeather(const json& args);
    // 示例工具函数：获取当前时间，无需参数
    static json getTime(const json& args);
};
