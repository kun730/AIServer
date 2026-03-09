#include <gtest/gtest.h>
#include "http/HttpRequest.h"

using namespace http;

TEST(HttpRequestTest, SetAndGetPath) {
    HttpRequest req;
    std::string path = "/test/path";
    req.setPath(path.data(), path.data() + path.size());

    EXPECT_EQ(req.getPath(), path);
}

TEST(HttpRequestTest, SetAndGetHeaders) {
    HttpRequest req;
    std::string headerLine = "Content-Type: application/json";
    // simulate parsing: start at begin, colon at position, end at end
    const char* start = headerLine.c_str();
    const char* colon = strchr(start, ':');
    const char* end = start + headerLine.size();
    req.addHeader(start, colon, end);

    EXPECT_EQ(req.getHeader("Content-Type"), "application/json");
}
