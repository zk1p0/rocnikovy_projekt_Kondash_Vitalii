#include <gtest/gtest.h>
#include "tree.h"

TEST(TreeTest, DefOrderHas16UniqueCells) {
    auto order = def_order();
    ASSERT_EQ(order.size(), 16u);

    bool used[4][4] = {{false}};
    for (auto [r, c] : order) {
        ASSERT_GE(r, 0);
        ASSERT_LT(r, 4);
        ASSERT_GE(c, 0);
        ASSERT_LT(c, 4);
        EXPECT_FALSE(used[r][c]);
        used[r][c] = true;
    }
}

TEST(TreeTest, AllGamesStatsAreReasonable) {
    auto order = def_order();
    TreeStats stats = all_games(order);

    EXPECT_GT(stats.nodes, 0);
    EXPECT_GT(stats.leaves, 0);

    EXPECT_LE(stats.max_depth, 16);

    EXPECT_GE(stats.nodes, stats.leaves);
}
