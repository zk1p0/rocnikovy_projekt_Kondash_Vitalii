#pragma once

#include <vector>
#include "positions.h"

enum class ShotRes {
    Miss,
    Hit
};

struct Shot {
    int row;
    int col;
    ShotRes result;
};


struct KnowState {
    std::vector<Position> possible_positions;
    std::vector<Shot> history;
};


KnowState start_state();

KnowState apply_shot(const KnowState& state, int row, int col, ShotRes result);