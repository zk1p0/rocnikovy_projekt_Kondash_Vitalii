#include <gtest/gtest.h>
#include <vector>
#include "strategy.h"

TEST(StrategyTest, DefaultStrategyIsValid) {
    Strategy s = default_strategy();
    EXPECT_TRUE(is_valid_strategy(s));
    EXPECT_EQ(s.size(), 16u);
}

TEST(StrategyTest, SnakeStrategyIsValid) {
    Strategy s = snake_strategy();
    EXPECT_TRUE(is_valid_strategy(s));
    EXPECT_EQ(s.size(), 16u);
}

TEST(StrategyTest, DiagonalStrategyIsValid) {
    Strategy s = diagonal_strategy();
    EXPECT_TRUE(is_valid_strategy(s));
    EXPECT_EQ(s.size(), 16u);
}

TEST(StrategyTest, RandomStrategyIsDeterministicForSameSeed) {
    Strategy a = random_strategy(42);
    Strategy b = random_strategy(42);
    EXPECT_EQ(a, b);
    EXPECT_TRUE(is_valid_strategy(a));
}

TEST(StrategyTest, EvaluateStrategyReturnsReasonableValues) {
    Strategy s = default_strategy();
    EvalResult e = evaluate_strategy(s);

    EXPECT_GE(e.average_moves, 1.0);
    EXPECT_LE(e.average_moves, 16.0);

    EXPECT_GE(e.min_moves, 1);
    EXPECT_LE(e.max_moves, 16);
    EXPECT_LE(e.min_moves, e.max_moves);

    EXPECT_GE(e.average_moves, static_cast<double>(e.min_moves));
    EXPECT_LE(e.average_moves, static_cast<double>(e.max_moves));
}

TEST(StrategyTest, OptimizeStrategyDoesNotWorsenResult) {
    Strategy s = default_strategy();

    EvalResult before = evaluate_strategy(s);
    Strategy best = optimize_strategy(s, 2, 20, 1);
    EvalResult after = evaluate_strategy(best);

    EXPECT_TRUE(is_valid_strategy(best));
    EXPECT_LE(after.average_moves, before.average_moves + 1e-9);
}