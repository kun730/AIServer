#pragma once
#include <string>
#include <vector>
#include <utility>
#include <iostream>
#include <sstream>
#include <memory>
#include <functional>
#include <unordered_map>
#include <string>

#include"AIStrategy.h"

// 策略工厂类，负责创建不同策略实例
class StrategyFactory {
public:
    using Creator = std::function<std::shared_ptr<AIStrategy>()>;

    // 获取单例实例
    static StrategyFactory& instance();
    // 注册策略
    void registerStrategy(const std::string& name, Creator creator);
    // 创建策略实例
    std::shared_ptr<AIStrategy> create(const std::string& name);

private:
    StrategyFactory() = default;
    std::unordered_map<std::string, Creator> m_creators; // 存储策略名称和对应的创建函数
};

// 模板注册器，自动注册策略到工厂
template<typename T>
struct StrategyRegister {
    StrategyRegister(const std::string& name) {
        StrategyFactory::instance().registerStrategy(name, [] {
            std::shared_ptr<AIStrategy> instance = std::make_shared<T>();
            return instance;
            });
    }
};

