#include"../../include/AIUtil/AIFactory.h"


StrategyFactory& StrategyFactory::instance() {
    static StrategyFactory factory;
    return factory;
}

void StrategyFactory::registerStrategy(const std::string& name, Creator creator) {
    m_creators[name] = std::move(creator);
}

std::shared_ptr<AIStrategy> StrategyFactory::create(const std::string& name) {
    auto it = m_creators.find(name);
    if (it == m_creators.end()) {
        throw std::runtime_error("Unknown strategy: " + name);
    }
    return it->second();
}
