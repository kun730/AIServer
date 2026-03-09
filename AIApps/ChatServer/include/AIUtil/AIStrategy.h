#pragma once
#include <string>
#include <vector>
#include <utility>
#include <iostream>
#include <sstream>
#include <memory>

#include "../../../../HttpServer/include/utils/JsonUtil.h"


// AIStrategy接口，定义了与不同AI模型交互的策略
class AIStrategy {
public:
    virtual ~AIStrategy() = default;

    // 获取API URL
    virtual std::string getApiUrl() const = 0;
    // 获取API Key
    virtual std::string getApiKey() const = 0;
    // 获取模型名称
    virtual std::string getModel() const = 0;
    // 构建请求体
    virtual json buildRequest(const std::vector<std::pair<std::string, long long>>& messages) const = 0;
    // 解析响应体，提取AI的回答
    virtual std::string parseResponse(const json& response) const = 0;

    bool isMCPModel = false; // 是否为MCP模型
};

// AliyunStrategy类，针对阿里云AI模型的策略实现
class AliyunStrategy : public AIStrategy {
public:
    AliyunStrategy() {
        const char* key = std::getenv("DASHSCOPE_API_KEY");
        if (!key) throw std::runtime_error("Aliyun API Key not found!");
        m_apiKey = key;
        isMCPModel = false;
    }

    std::string getApiUrl() const override;
    std::string getApiKey() const override;
    std::string getModel() const override;
    // 构建请求体，包含模型名称和消息列表
    json buildRequest(const std::vector<std::pair<std::string, long long>>& messages) const override;
    // 解析响应体，提取AI的回答
    std::string parseResponse(const json& response) const override;

private:
    std::string m_apiKey; // 存储API Key
};

// DouBaoStrategy类，针对通义千问AI模型的策略实现
class DouBaoStrategy : public AIStrategy {
public:
    DouBaoStrategy() {
        const char* key = std::getenv("DOUBAO_API_KEY");
        if (!key) throw std::runtime_error("DOUBAO API Key not found!");
        m_apiKey = key;
        isMCPModel = false;
    }
    std::string getApiUrl() const override;
    std::string getApiKey() const override;
    std::string getModel() const override;
    // 构建请求体，包含模型名称和消息列表
    json buildRequest(const std::vector<std::pair<std::string, long long>>& messages) const override;
    // 解析响应体，提取AI的回答
    std::string parseResponse(const json& response) const override;

private:
    std::string m_apiKey; // 存储API Key
};

// AliyunRAGStrategy类，针对阿里云RAG模型的策略实现
class AliyunRAGStrategy : public AIStrategy {
public:
    AliyunRAGStrategy() {
        const char* key = std::getenv("DASHSCOPE_API_KEY");
        if (!key) throw std::runtime_error("Aliyun API Key not found!");
        m_apiKey = key;
        isMCPModel = false;
    }

    std::string getApiUrl() const override;
    std::string getApiKey() const override;
    std::string getModel() const override;
    // 构建请求体，包含消息列表
    json buildRequest(const std::vector<std::pair<std::string, long long>>& messages) const override;
    // 解析响应体，提取AI的回答
    std::string parseResponse(const json& response) const override;

private:
    std::string m_apiKey; // 存储API Key
};

// AliyunMcpStrategy类，针对阿里云MCP模型的策略实现
class AliyunMcpStrategy : public AIStrategy {
public:
    AliyunMcpStrategy() {
        const char* key = std::getenv("DASHSCOPE_API_KEY");
        if (!key) throw std::runtime_error("Aliyun API Key not found!");
        m_apiKey = key;
        isMCPModel = true;
    }

    std::string getApiUrl() const override;
    std::string getApiKey() const override;
    std::string getModel() const override;
    // 构建请求体，包含模型名称和消息列表
    json buildRequest(const std::vector<std::pair<std::string, long long>>& messages) const override;
    // 解析响应体，提取AI的回答
    std::string parseResponse(const json& response) const override;

private:
    std::string m_apiKey; // 存储API Key
};







