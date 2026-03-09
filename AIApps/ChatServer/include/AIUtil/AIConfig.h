#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <regex>
#include <fstream>
#include <sstream>
#include <iostream>
#include "../../../../HttpServer/include/utils/JsonUtil.h"  // 使用 nlohmann::json 库处理 JSON 数据

// 工具结构体，包含工具名称、参数说明和描述
struct AITool {
    std::string name;
    std::unordered_map<std::string, std::string> params;
    std::string desc;
};

// 工具调用结构体，包含工具名称、参数和是否为工具调用的标志
struct AIToolCall {
    std::string toolName;
    json args;
    bool isToolCall = false;
};

// AIConfig类，负责加载AI配置文件，构建提示词，以及解析AI响应中的工具调用信息
class AIConfig {
public:
    // 从配置文件加载提示词模板和工具列表
    bool loadFromFile(const std::string& path);
    // 构建提示词，替换 {{user_input}} 占位符
    std::string buildPrompt(const std::string& userInput) const;
    // 解析AI响应，提取工具调用信息
    AIToolCall parseAIResponse(const std::string& response) const;
    // 构建工具调用结果的提示词，包含原始用户输入、工具名称、参数和结果
    std::string buildToolResultPrompt(const std::string& userInput,const std::string& toolName,const json& toolArgs,const json& toolResult) const;

private:
    std::string m_promptTemplate; // 包含 {{user_input}} 的提示词模板
    std::vector<AITool> m_tools; // 可用工具列表，包含工具名称、参数说明和描述

    std::string buildToolList() const; // 构建工具列表字符串，用于提示词中展示
};
