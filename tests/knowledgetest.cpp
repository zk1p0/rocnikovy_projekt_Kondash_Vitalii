#include <gtest/gtest.h>
#include "knowledge.h"

static bool has_ship_at(const Position& pos, int row, int col) {
    int id = row * 4 + col;
    ShipCell mask = static_cast<ShipCell>(1u << id);
    bool in_first  = (pos.ship1 & mask) != 0;
    bool in_second = (pos.ship2 & mask) != 0;
    return in_first || in_second;
}

/*before the first shot*/
TEST(KnowledgeTest, InitialStateHasAllPositionsAndNoShots) {
    KnowState s = start_state();

    EXPECT_EQ(s.possible_positions.size(), 76u);
    EXPECT_TRUE(s.history.empty());
}


TEST(KnowledgeTest, MissEliminatesAllPositionsWithShipInThatCell) {
    KnowState s = start_state();

    int row = 0;
    int col = 0;

    s = apply_shot(s, row, col, ShotRes::Miss);

    ASSERT_EQ(s.history.size(), 1u);
    EXPECT_EQ(s.history[0].row, row);
    EXPECT_EQ(s.history[0].col, col);
    EXPECT_EQ(s.history[0].result, ShotRes::Miss);

    for (const auto& pos : s.possible_positions) {
        EXPECT_FALSE(has_ship_at(pos, row, col));
    }
}

TEST(KnowledgeTest, HitKeepsOnlyPositionsWithShipInThatCell) {
    auto all = gen_all_location();
    int hit_row = -1;
    int hit_col = -1;
    bool found = false;

    for (int r = 0; r < 4 && !found; ++r) {
        for (int c = 0; c < 4 && !found; ++c) {
            for (const auto& pos : all) {
                if (has_ship_at(pos, r, c)) {
                    hit_row = r;
                    hit_col = c;
                    found = true;
                    break;
                }
            }
        }
    }

    ASSERT_TRUE(found);

    KnowState s = start_state();
    s = apply_shot(s, hit_row, hit_col, ShotRes::Hit);

    ASSERT_EQ(s.history.size(), 1u);
    EXPECT_EQ(s.history[0].row, hit_row);
    EXPECT_EQ(s.history[0].col, hit_col);
    EXPECT_EQ(s.history[0].result, ShotRes::Hit);

    ASSERT_FALSE(s.possible_positions.empty());
    for (const auto& pos : s.possible_positions) {
        EXPECT_TRUE(has_ship_at(pos, hit_row, hit_col));
    }
}