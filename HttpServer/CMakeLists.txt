# HttpServer: lightweight HTTP server library used by ChatServer

# Collect sources
file(GLOB_RECURSE HTTP_SERVER_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(httpserver STATIC ${HTTP_SERVER_SOURCES})

target_include_directories(httpserver
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/include/http
        ${CMAKE_CURRENT_SOURCE_DIR}/include/middleware
        ${CMAKE_CURRENT_SOURCE_DIR}/include/router
        ${CMAKE_CURRENT_SOURCE_DIR}/include/session
        ${CMAKE_CURRENT_SOURCE_DIR}/include/ssl
        ${CMAKE_CURRENT_SOURCE_DIR}/include/utils
)

# Dependencies
target_link_libraries(httpserver
    PUBLIC
        Threads::Threads
        OpenSSL::SSL
        OpenSSL::Crypto
        Boost::system
        Boost::thread
        nlohmann_json::nlohmann_json
        ${AISERVER_MUDUO_BASE_LIB}
        ${AISERVER_MUDUO_NET_LIB}
)

# MySQL Connector/C++ (optional, warning printed from top-level CMakeLists)
if(AISERVER_MYSQLCPP_CONN_LIB)
    target_link_libraries(httpserver PUBLIC ${AISERVER_MYSQLCPP_CONN_LIB})
endif()
if(AISERVER_MYSQLCLIENT_LIB)
    target_link_libraries(httpserver PUBLIC ${AISERVER_MYSQLCLIENT_LIB})
endif()
if(AISERVER_MYSQL_INCLUDE_DIR)
    target_include_directories(httpserver PUBLIC ${AISERVER_MYSQL_INCLUDE_DIR})
endif()
if(AISERVER_CPPCONN_INCLUDE_DIR)
    target_include_directories(httpserver PUBLIC ${AISERVER_CPPCONN_INCLUDE_DIR})
endif()
