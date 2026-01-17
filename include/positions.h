#pragma once

#include <vector>
#include <cstdint>

using ShipCell = std::uint16_t;

std::vector<ShipCell> gen_location();

struct Position  {
  ShipCell ship1;
  ShipCell ship2;
};

std::vector<Position> gen_all_location();

void print_position(const Position& pos);