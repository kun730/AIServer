# Unit tests for AIServer

# Prefer system-installed GTest. If not found, fetch it.
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1
    )
    FetchContent_MakeAvailable(googletest)
endif()

file(GLOB_RECURSE AISERVER_TEST_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

# Include essential project sources needed for unit tests
list(APPEND AISERVER_TEST_SOURCES
    "${CMAKE_SOURCE_DIR}/AIApps/ChatServer/src/AIUtil/ImageRecognizer.cpp"
)

add_executable(AIServerTests ${AISERVER_TEST_SOURCES})

target_include_directories(AIServerTests
    PRIVATE
        ${CMAKE_SOURCE_DIR}/HttpServer/include
        ${CMAKE_SOURCE_DIR}/AIApps/ChatServer/include
)

target_link_libraries(AIServerTests
    PRIVATE
        GTest::gtest
        GTest::gtest_main
        httpserver
        Threads::Threads
        ${AISERVER_MUDUO_BASE_LIB}
        ${AISERVER_MUDUO_NET_LIB}
        ${AISERVER_OPENCV_LIBS}
        ${AISERVER_ONNXRUNTIME_LIB}
        ${AISERVER_CURL_LIBRARIES}
)

add_test(NAME AIServerTests COMMAND AIServerTests)
