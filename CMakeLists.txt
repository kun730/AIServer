cmake_minimum_required(VERSION 3.16)
project(AIServer VERSION 0.1 LANGUAGES CXX)

# Use a modern C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable compile options for better portability / warnings
if (MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find common dependencies
find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(Boost REQUIRED COMPONENTS system thread)
find_package(OpenCV REQUIRED)
find_package(CURL REQUIRED)

# Find ONNX Runtime (used by ImageRecognizer)
find_path(ONNXRUNTIME_INCLUDE_DIR NAMES onnxruntime_cxx_api.h)
find_library(ONNXRUNTIME_LIB NAMES onnxruntime)
if(NOT ONNXRUNTIME_INCLUDE_DIR OR NOT ONNXRUNTIME_LIB)
    message(FATAL_ERROR "Could not find ONNX Runtime (onnxruntime). Please install it or set ONNXRUNTIME_INCLUDE_DIR / ONNXRUNTIME_LIB.")
endif()

# Find Muduo (may not provide CMake config; locate libraries directly)
find_library(MUDUO_BASE_LIB NAMES muduo_base)
find_library(MUDUO_NET_LIB NAMES muduo_net)
if(NOT MUDUO_BASE_LIB OR NOT MUDUO_NET_LIB)
    message(FATAL_ERROR "Could not find Muduo libraries (muduo_base, muduo_net). Please install Muduo and ensure the libraries are discoverable by the linker.")
endif()

# Find MySQL / Connector/C++ (used by HttpServer)
find_library(MYSQLCPP_CONN_LIB NAMES mysqlcppconn mysqlcppconn8)
find_library(MYSQLCLIENT_LIB NAMES mysqlclient)
find_path(MYSQL_INCLUDE_DIR NAMES mysql/mysql.h)
find_path(CPPCONN_INCLUDE_DIR NAMES cppconn/connection.h)
if(NOT MYSQLCPP_CONN_LIB OR NOT MYSQLCLIENT_LIB OR NOT MYSQL_INCLUDE_DIR OR NOT CPPCONN_INCLUDE_DIR)
    message(WARNING "MySQL Connector/C++ and/or MySQL client libraries or headers were not found.\n" 
                    "You may need to install them or pass -DMYSQLCPP_CONN_LIB=... -DMYSQLCLIENT_LIB=... -DMYSQL_INCLUDE_DIR=... -DCPPCONN_INCLUDE_DIR=... to CMake.")
endif()

# Find SimpleAmqpClient / rabbitmq-c (used for RabbitMQ support)
find_library(SIMPLE_AMQP_CLIENT_LIB NAMES SimpleAmqpClient simpleamqpclient)
find_path(SIMPLE_AMQP_CLIENT_INCLUDE_DIR NAMES SimpleAmqpClient/SimpleAmqpClient.h)
if(NOT SIMPLE_AMQP_CLIENT_LIB OR NOT SIMPLE_AMQP_CLIENT_INCLUDE_DIR)
    message(WARNING "SimpleAmqpClient / rabbitmq-c libraries or headers were not found.\n" 
                    "You may need to install them or pass -DSIMPLE_AMQP_CLIENT_LIB=... -DSIMPLE_AMQP_CLIENT_INCLUDE_DIR=... to CMake.")
endif()

# Make found libraries available to subprojects
set(AISERVER_MUDUO_BASE_LIB ${MUDUO_BASE_LIB} CACHE INTERNAL "Muduo base library")
set(AISERVER_MUDUO_NET_LIB ${MUDUO_NET_LIB} CACHE INTERNAL "Muduo net library")
set(AISERVER_MYSQLCPP_CONN_LIB ${MYSQLCPP_CONN_LIB} CACHE INTERNAL "MySQL Connector/C++ library")
set(AISERVER_MYSQLCLIENT_LIB ${MYSQLCLIENT_LIB} CACHE INTERNAL "MySQL client library")
set(AISERVER_MYSQL_INCLUDE_DIR ${MYSQL_INCLUDE_DIR} CACHE INTERNAL "MySQL include directory")
set(AISERVER_CPPCONN_INCLUDE_DIR ${CPPCONN_INCLUDE_DIR} CACHE INTERNAL "MySQL C++ Connector include directory")
set(AISERVER_SIMPLE_AMQP_CLIENT_LIB ${SIMPLE_AMQP_CLIENT_LIB} CACHE INTERNAL "SimpleAmqpClient library")
set(AISERVER_SIMPLE_AMQP_CLIENT_INCLUDE_DIR ${SIMPLE_AMQP_CLIENT_INCLUDE_DIR} CACHE INTERNAL "SimpleAmqpClient include directory")

set(AISERVER_OPENCV_LIBS ${OpenCV_LIBS} CACHE INTERNAL "OpenCV libraries")
set(AISERVER_OPENCV_INCLUDE_DIRS ${OpenCV_INCLUDE_DIRS} CACHE INTERNAL "OpenCV include directories")
set(AISERVER_CURL_LIBRARIES ${CURL_LIBRARIES} CACHE INTERNAL "libcurl libraries")
set(AISERVER_CURL_INCLUDE_DIRS ${CURL_INCLUDE_DIRS} CACHE INTERNAL "libcurl include directories")
set(AISERVER_ONNXRUNTIME_LIB ${ONNXRUNTIME_LIB} CACHE INTERNAL "ONNX Runtime library")
set(AISERVER_ONNXRUNTIME_INCLUDE_DIR ${ONNXRUNTIME_INCLUDE_DIR} CACHE INTERNAL "ONNX Runtime include directory")

# Subprojects
add_subdirectory(HttpServer)
add_subdirectory(AIApps/ChatServer)

# Optional unit tests
option(ENABLE_UNIT_TESTS "Enable building unit tests" ON)
if(ENABLE_UNIT_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
