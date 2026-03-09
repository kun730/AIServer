#pragma once

#include <atomic>
#include <memory>
#include <tuple>
#include <unordered_map>
#include <mutex>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>


#include "../../../HttpServer/include/http/HttpServer.h"
#include "../../../HttpServer/include/utils/MysqlUtil.h"
#include "../../../HttpServer/include/utils/FileUtil.h"
#include "../../../HttpServer/include/utils/JsonUtil.h"
#include"AIUtil/AISpeechProcessor.h"
#include"AIUtil/AIHelper.h"
#include"AIUtil/ImageRecognizer.h"
#include"AIUtil/base64.h"
#include"AIUtil/MQManager.h"


class ChatLoginHandler;
class ChatRegisterHandler;
class ChatLogoutHandler;
class ChatHandler;
class ChatEntryHandler;
class ChatSendHandler;
class ChatHistoryHandler;

class AIMenuHandler;
class AIUploadHandler;
class AIUploadSendHandler;


class ChatCreateAndSendHandler;
class ChatSessionsHandler;
class ChatSpeechHandler;

// ChatServer类，负责管理HTTP服务器、路由、会话和在线用户等核心功能
class ChatServer 
{
public:
	
	ChatServer(int port,
		const std::string& name,
		muduo::net::TcpServer::Option option = muduo::net::TcpServer::kNoReusePort);
	
	// 设置线程数
	void setThreadNum(int numThreads);
	// 启动服务器
	void start();
	// 初始化聊天消息，从MySQL加载历史消息到内存
	void initChatMessage();

private:
	friend class ChatLoginHandler;
	friend class ChatRegisterHandler;
	friend  ChatLogoutHandler;
	friend class ChatHandler;
	friend class ChatEntryHandler;
	friend class ChatSendHandler;
	friend class AIMenuHandler;
	friend class AIUploadHandler;
	friend class AIUploadSendHandler;
	friend class ChatHistoryHandler;

	friend class ChatCreateAndSendHandler;
	friend class ChatSessionsHandler;
	friend class ChatSpeechHandler;

private:
	void initialize(); // 初始化函数，设置路由、会话管理器和中间件
	void initializeSession(); // 初始化会话管理器
	void initializeRouter(); // 初始化路由
	void initializeMiddleware(); // 初始化中间件
	
	// 从MySQL加载历史消息到内存
	void readDataFromMySQL();
	// 打包HTTP响应，设置状态行、响应头和响应体
	void packageResp(const std::string& version, http::HttpResponse::HttpStatusCode statusCode,
		const std::string& statusMsg, bool close, const std::string& contentType,
		int contentLen, const std::string& body, http::HttpResponse* resp);
    
    // 设置会话管理器
	void setSessionManager(std::unique_ptr<http::session::SessionManager> manager)
	{
		m_httpServer.setSessionManager(std::move(manager));
	}
    // 获取会话管理器
	http::session::SessionManager* getSessionManager() const
	{
		return m_httpServer.getSessionManager();
	}

	http::HttpServer	            m_httpServer; // HTTP服务器对象
	http::MysqlUtil		            m_mysqlUtil;  // MySQL工具对象
	std::unordered_map<int, bool>	m_onlineUsers; // 在线用户列表，key为用户ID，value为在线状态
	std::mutex	                    m_mutexForOnlineUsers; // 保护在线用户列表的互斥锁

	// std::unordered_map<int, std::shared_ptr<AIHelper>> chatInformation;

	// key: userId, value: map<sessionId, AIHelper>
	std::unordered_map<int, std::unordered_map<std::string,std::shared_ptr<AIHelper> > > chatInformation;
	std::mutex	mutexForChatInformation; // 保护chatInformation的互斥锁

	// key: sessionId, value: ImageRecognizer
	std::unordered_map<int, std::shared_ptr<ImageRecognizer> > ImageRecognizerMap;
	std::mutex	mutexForImageRecognizerMap; // 保护ImageRecognizerMap的互斥锁

	// key: userId, value: vector<sessionId>
	std::unordered_map<int,std::vector<std::string> > sessionsIdsMap;
	std::mutex mutexForSessionsId; // 保护sessionsIdsMap的互斥锁
}; 