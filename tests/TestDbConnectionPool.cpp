#include <gtest/gtest.h>
#include "utils/db/DbConnectionPool.h"
#include "utils/db/DbException.h"

using namespace http;

TEST(DbConnectionPoolTest, GetConnectionBeforeInitThrows) {
    // Ensure the singleton is uninitialized (may already be initialized by other tests).
    // The behavior should be consistent: if not initialized, getConnection throws.
    EXPECT_THROW(
        http::db::DbConnectionPool::getInstance().getConnection(),
        http::db::DbException);
}
