#include "SessionContext.h"
#include <gtest/gtest.h>

TEST(SessionPersistenceTest, SaveAndLoadWorks) {
    SessionContext ctx;
    ctx.nwkSKey = std::vector<uint8_t>(16, 1);
    ctx.appSKey = std::vector<uint8_t>(16, 2);
    ctx.fCntUp = 123;
    ctx.fCntDown = 456;

    ASSERT_TRUE(SessionStorage::saveSessionContext(ctx, "session.bin"));

    SessionContext loaded;
    ASSERT_TRUE(SessionStorage::loadSessionContext(loaded, "session.bin"));

    EXPECT_EQ(ctx.nwkSKey, loaded.nwkSKey);
    EXPECT_EQ(ctx.appSKey, loaded.appSKey);
    EXPECT_EQ(ctx.fCntUp, loaded.fCntUp);
    EXPECT_EQ(ctx.fCntDown, loaded.fCntDown);
}
