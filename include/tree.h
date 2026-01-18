#pragma once

#include <vector>
#include <utility>
#include "knowledge.h"


struct TreeStats  {
    int nodes = 0;
    int leaves = 0;
    int max_depth = 0;
};


std::vector<std::pair<int,int>> def_order();

TreeStats all_games(const std::vector<std::pair<int,int>>& order);
