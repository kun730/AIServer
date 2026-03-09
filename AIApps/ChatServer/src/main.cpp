#include <string>
#include <iostream>
#include <thread>
#include <chrono>
#include <muduo/net/TcpServer.h>
#include <muduo/base/Logging.h>
#include <muduo/net/EventLoop.h>

#include"../include/ChatServer.h"

const std::string RABBITMQ_HOST = "localhost";
const std::string QUEUE_NAME = "sql_queue";
const int THREAD_NUM = 2;

// 这个函数用于执行MySQL操作，供RabbitMQ线程池调用
void executeMysql(const std::string sql) {
    http::MysqlUtil m_mysqlUtil;
    m_mysqlUtil.executeUpdate(sql);
}


int main(int argc, char* argv[]) {
	LOG_INFO << "pid = " << getpid();
	std::string serverName = "ChatServer";
	int port = 80;
    // 解析命令行参数，支持 -p 指定端口号 
    int opt;
    const char* str = "p:";
    while ((opt = getopt(argc, argv, str)) != -1)
    {
        switch (opt)
        {
        case 'p':
        {
            port = atoi(optarg);
            break;
        }
        default:
            break;
        }
    }
    muduo::Logger::setLogLevel(muduo::Logger::WARN);

    // 初始化ChatServer并启动
    ChatServer server(port, serverName);
    server.setThreadNum(4);
    
    std::this_thread::sleep_for(std::chrono::seconds(2));
    // 启动前先从MySQL加载历史消息到内存
    server.initChatMessage();    
    // 初始化RabbitMQ线程池
    RabbitMQThreadPool pool(RABBITMQ_HOST, QUEUE_NAME, THREAD_NUM, executeMysql);
    // 启动线程池，处理消息队列中的MySQL操作
    pool.start();
    // 启动服务器，监听HTTP请求
    server.start();
}
