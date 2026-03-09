#pragma once

#include <SimpleAmqpClient/SimpleAmqpClient.h>
#include <vector>
#include <mutex>
#include <memory>
#include <atomic>
#include <thread>
#include <iostream>
#include <chrono>
#include <functional>

// RabbitMQ连接管理类，使用连接池实现线程安全的消息发布
class MQManager {
public:
    // 获取单例实例
    static MQManager& instance() {
        static MQManager mgr;
        return mgr;
    }
    // 发布消息到指定队列
    void publish(const std::string& queue, const std::string& msg);

private:
    // MQ连接结构体，包含连接对象和互斥锁
    struct MQConn {
        AmqpClient::Channel::ptr_t channel;
        std::mutex mtx;
    };
    // 构造函数，初始化连接池
    MQManager(size_t poolSize = 5);
    // 禁止复制和赋值
    MQManager(const MQManager&) = delete;
    MQManager& operator=(const MQManager&) = delete;

    std::vector<std::shared_ptr<MQConn>>    m_pool; // 连接池
    size_t                                  m_poolSize; // 连接池大小
    std::atomic<size_t>                     m_counter; // 轮询计数器，用于分配连接
};

// RabbitMQ线程池类，负责创建工作线程并处理消息队列中的任务
class RabbitMQThreadPool {
public:

    using HandlerFunc = std::function<void(const std::string&)>;
    // 构造函数，初始化线程池参数
    RabbitMQThreadPool(const std::string& host,
        const std::string& queue,
        int thread_num,
        HandlerFunc handler)
        : m_stop(false),
        m_rabbitmq_host(host),
        m_queue_name(queue),
        m_thread_num(thread_num),
        m_handler(handler) {}

    // 启动线程池，创建工作线程并连接RabbitMQ    
    void start();
    // 停止线程池，通知工作线程退出并等待它们完成
    void shutdown();

    // 析构函数，确保线程池被正确关闭
    ~RabbitMQThreadPool() {
        shutdown();
    }

private:
    // 工作线程函数，负责连接RabbitMQ并处理消息
    void worker(int id);

private:
    std::vector<std::thread>    m_workers; // 线程池
    std::atomic<bool>           m_stop; // 线程池停止标志
    std::string                 m_queue_name; // RabbitMQ队列名称
    int                         m_thread_num; // 线程数量
    std::string                 m_rabbitmq_host; // RabbitMQ服务器地址
    HandlerFunc                 m_handler; // 消息处理函数
};
