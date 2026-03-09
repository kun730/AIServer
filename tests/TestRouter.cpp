#include <gtest/gtest.h>
#include "http/HttpRequest.h"
#include "http/HttpResponse.h"
#include "router/Router.h"

using namespace http;

struct DummyHandler : public router::RouterHandler {
    bool called = false;
    void handle(const HttpRequest& req, HttpResponse* resp) override {
        called = true;
        resp->setStatusCode(HttpResponse::k200Ok);
    }
};

TEST(RouterTest, ExactMatchHandlerInvoked) {
    router::Router router;
    auto handler = std::make_shared<DummyHandler>();
    router.registerHandler(HttpRequest::kGet, "/foo", handler);

    HttpRequest req;
    const char* method = "GET";
    req.setMethod(method, method + 3);
    std::string path = "/foo";
    req.setPath(path.data(), path.data() + path.size());

    HttpResponse resp;
    bool routed = router.route(req, &resp);

    EXPECT_TRUE(routed);
    EXPECT_TRUE(handler->called);
    EXPECT_EQ(resp.getStatusCode(), HttpResponse::k200Ok);
}

TEST(RouterTest, CallbackMatchInvoked) {
    router::Router router;
    bool callbackCalled = false;
    router.registerCallback(HttpRequest::kGet, "/bar", [&](const HttpRequest&, HttpResponse* resp) {
        callbackCalled = true;
        resp->setStatusCode(HttpResponse::k204NoContent);
    });

    HttpRequest req;
    const char* method = "GET";
    req.setMethod(method, method + 3);
    std::string path = "/bar";
    req.setPath(path.data(), path.data() + path.size());

    HttpResponse resp;
    bool routed = router.route(req, &resp);

    EXPECT_TRUE(routed);
    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(resp.getStatusCode(), HttpResponse::k204NoContent);
}

TEST(RouterTest, MissingRouteReturnsFalse) {
    router::Router router;

    HttpRequest req;
    const char* method = "GET";
    req.setMethod(method, method + 3);
    std::string path = "/missing";
    req.setPath(path.data(), path.data() + path.size());

    HttpResponse resp;
    bool routed = router.route(req, &resp);
    EXPECT_FALSE(routed);
}
