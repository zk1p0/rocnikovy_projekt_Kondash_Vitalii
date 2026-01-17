#include <gtest/gtest.h>
#include "positions.h"
#include <set>

//count the number of set bits
int count_bits(ShipCell s)  {
    int bits = 0;
    for (int i = 0; i < 16; i++)  {
        if (s & static_cast<ShipCell>(1u << i))  {
            bits++;
        }
    }
    return bits;

}

TEST(PositionsTest, SingleShipHasThreeCells) {
    auto ships = gen_location();
    for (ShipCell s : ships) {
        EXPECT_EQ(count_bits(s), 3) << "error: ship has not 3 cells";
    }
}


TEST(PositionsTest, SingleShipCountIs16) {
    auto ships = gen_location();
    EXPECT_EQ(ships.size(), 16u);
}

TEST(PositionsTest, SingleShipsAreUnique) {
    auto ships = gen_location();
    std::set<ShipCell> ship_set(ships.begin(), ships.end());
    EXPECT_EQ(ship_set.size(), ships.size());
}

TEST(PositionsTest, ShipsDoNotOverlap) {
    auto positions = gen_all_location();
    for (const auto& p : positions) {
        EXPECT_EQ(p.ship1 & p.ship2, 0)
            << "error: ships overlap";
    }
}

TEST(PositionsTest, TwoShipConfigCountIs76) {
    auto positions = gen_all_location();
    EXPECT_EQ(positions.size(), 76u);
}