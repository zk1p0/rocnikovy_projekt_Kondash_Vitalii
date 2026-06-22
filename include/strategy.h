#pragma once

#include <utility>
#include <vector>
#include "knowledge.h"
#include "positions.h"


using Move = std::pair<int, int>;

using Strategy = std::vector<Move>;

struct EvalResult {
    double average_moves = 0.0;
    int min_moves = 0;
    int max_moves = 0;
};

Strategy default_strategy();

Strategy snake_strategy();

Strategy diagonal_strategy();

Strategy random_strategy(unsigned seed = 1);

bool is_valid_strategy(const Strategy& strategy);

void print_strategy(const Strategy& strategy);

int simulate_game(const Strategy& strategy, const Position& real);

EvalResult evaluate_strategy(const Strategy& strategy);

Strategy optimize_strategy(const Strategy& start, int restarts = 8, int steps_per_restart = 400, unsigned seed = 1);