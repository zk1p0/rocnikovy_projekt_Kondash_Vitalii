#include "strategy.h"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

using namespace std;


static Strategy all_cells() {
    Strategy s;
    s.reserve(16);

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            s.push_back({r, c});
        }
    }

    return s;
}

Strategy default_strategy() {
    return all_cells();
}

Strategy snake_strategy() {
    Strategy s;
    s.reserve(16);

    for (int r = 0; r < 4; ++r) {
        if (r % 2 == 0) {
            for (int c = 0; c < 4; ++c) {
                s.push_back({r, c});
            }
        } else {
            for (int c = 3; c >= 0; --c) {
                s.push_back({r, c});
            }
        }
    }

    return s;
}

Strategy diagonal_strategy() {
    Strategy s = all_cells();

    sort(s.begin(), s.end(),
         [](const Move& a, const Move& b) {
             int sa = a.first + a.second;
             int sb = b.first + b.second;

             if (sa != sb) return sa < sb;
             if (a.first != b.first) return a.first < b.first;
             return a.second < b.second;
         });

    return s;
}

Strategy random_strategy(unsigned seed) {
    Strategy s = all_cells();
    mt19937 rng(seed);
    shuffle(s.begin(), s.end(), rng);
    return s;
}

bool is_valid_strategy(const Strategy& strategy) {
    if (strategy.size() != 16) {
        return false;
    }

    bool used[4][4] = {{false}};

    for (const auto& [r, c] : strategy) {
        if (r < 0 || r >= 4 || c < 0 || c >= 4) {
            return false;
        }
        if (used[r][c]) {
            return false;
        }
        used[r][c] = true;
    }

    return true;
}

void print_strategy(const Strategy& strategy) {
    for (std::size_t i = 0; i < strategy.size(); ++i) {
        cout << i + 1 << ": (" << strategy[i].first
             << ", " << strategy[i].second << ")\n";
    }
}

static bool ship_at(const Position& pos, int r, int c) {
    int id = r * 4 + c;
    ShipCell mask = static_cast<ShipCell>(1u << id);
    return ((pos.ship1 & mask) != 0) || ((pos.ship2 & mask) != 0);
}

int simulate_game(const Strategy& strategy, const Position& real) {
    assert(is_valid_strategy(strategy));

    KnowState state = start_state();
    int moves = 0;

    for (const auto& shot : strategy) {
        int r = shot.first;
        int c = shot.second;

        bool hit = ship_at(real, r, c);
        state = apply_shot(state, r, c, hit ? ShotRes::Hit : ShotRes::Miss);

        ++moves;

        if (state.possible_positions.size() == 1) {
            break;
        }
    }

    return moves;
}

EvalResult evaluate_strategy(const Strategy& strategy) {
    assert(is_valid_strategy(strategy));

    const auto all = gen_all_location();

    double total = 0.0;
    int min_moves = std::numeric_limits<int>::max();
    int max_moves = 0;

    for (const auto& real : all) {
        int moves = simulate_game(strategy, real);
        total += moves;
        min_moves = std::min(min_moves, moves);
        max_moves = std::max(max_moves, moves);
    }

    if (all.empty()) {
        return {};
    }

    EvalResult result;
    result.average_moves = total / all.size();
    result.min_moves = min_moves;
    result.max_moves = max_moves;
    return result;
}

static Strategy shuffled_strategy(mt19937& rng) {
    Strategy s = all_cells();
    shuffle(s.begin(), s.end(), rng);
    return s;
}

Strategy optimize_strategy(const Strategy& start,
                           int restarts,
                           int steps_per_restart,
                           unsigned seed) {
    mt19937 rng(seed);

    Strategy initial = is_valid_strategy(start) ? start : default_strategy();
    Strategy global_best = initial;
    EvalResult global_best_eval = evaluate_strategy(global_best);

    uniform_int_distribution<int> cell_dist(0, 15);

    for (int restart = 0; restart < restarts; ++restart) {
        Strategy current;
        if (restart == 0 && is_valid_strategy(start)) {
            current = start;
        } else {
            current = shuffled_strategy(rng);
        }

        EvalResult current_eval = evaluate_strategy(current);

        for (int step = 0; step < steps_per_restart; ++step) {
            Strategy candidate = current;

            int a = cell_dist(rng);
            int b = cell_dist(rng);
            while (b == a) {
                b = cell_dist(rng);
            }

            swap(candidate[a], candidate[b]);

            EvalResult cand_eval = evaluate_strategy(candidate);

            if (cand_eval.average_moves <= current_eval.average_moves) {
                current = std::move(candidate);
                current_eval = cand_eval;
            }
        }

        if (current_eval.average_moves < global_best_eval.average_moves) {
            global_best = current;
            global_best_eval = current_eval;
        }
    }

    return global_best;
}