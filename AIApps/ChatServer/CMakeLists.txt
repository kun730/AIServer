# ChatServer executable

file(GLOB_RECURSE CHAT_SERVER_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(ChatServer ${CHAT_SERVER_SOURCES})

target_include_directories(ChatServer
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/include/handlers
        ${CMAKE_CURRENT_SOURCE_DIR}/include/AIUtil
        ${CMAKE_SOURCE_DIR}/HttpServer/include
        ${AISERVER_OPENCV_INCLUDE_DIRS}
        ${AISERVER_ONNXRUNTIME_INCLUDE_DIR}
        ${AISERVER_CURL_INCLUDE_DIRS}
)

target_link_libraries(ChatServer
    PRIVATE
        httpserver
        Threads::Threads
        ${AISERVER_MUDUO_BASE_LIB}
        ${AISERVER_MUDUO_NET_LIB}
        ${AISERVER_OPENCV_LIBS}
        ${AISERVER_ONNXRUNTIME_LIB}
        ${AISERVER_CURL_LIBRARIES}
)

# RabbitMQ / SimpleAmqpClient
if(AISERVER_SIMPLE_AMQP_CLIENT_LIB)
    target_link_libraries(ChatServer PRIVATE ${AISERVER_SIMPLE_AMQP_CLIENT_LIB})
endif()
if(AISERVER_SIMPLE_AMQP_CLIENT_INCLUDE_DIR)
    target_include_directories(ChatServer PRIVATE ${AISERVER_SIMPLE_AMQP_CLIENT_INCLUDE_DIR})
endif()

# MySQL connector libraries (if not already linked via httpserver)
if(AISERVER_MYSQLCPP_CONN_LIB)
    target_link_libraries(ChatServer PRIVATE ${AISERVER_MYSQLCPP_CONN_LIB})
endif()
if(AISERVER_MYSQLCLIENT_LIB)
    target_link_libraries(ChatServer PRIVATE ${AISERVER_MYSQLCLIENT_LIB})
endif()
