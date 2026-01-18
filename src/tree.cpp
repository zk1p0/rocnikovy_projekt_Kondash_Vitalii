#include "tree.h"
#include "positions.h"
#include <algorithm>

using namespace std;

/* Fixed shooting order on 4x4 board: (0,0), (0,1), ..., (3,3). */
vector<pair<int,int>> def_order()  {
    vector<pair<int,int>> order;
    order.reserve(16);
    for (int r = 0; r < 4; ++r)  {
        for (int c = 0; c < 4; ++c)  {
            order.push_back({r, c});
        }
    }

    return order;
}

/* Check if there is a ship in cell (row, col) for a given position. */
static bool ship_at(const Position& pos, int row, int col)  {
    int id = row * 4 + col;
    ShipCell mask = static_cast<ShipCell>(1u << id);
    bool in_first  = (pos.ship1 & mask) != 0;
    bool in_second = (pos.ship2 & mask) != 0;
    return in_first || in_second;
}


static void explore(const KnowState& state, int depth, const std::vector<std::pair<int,int>>& order, TreeStats& stats)  {
    stats.nodes++;

    if (depth >= static_cast<int>(order.size()) ||
        state.possible_positions.empty()) {

        stats.leaves++;
        if (depth > stats.max_depth) {
            stats.max_depth = depth;
        }
        return;
    }

    int row = order[depth].first;
    int col = order[depth].second;
    bool with_ship = false;
    bool without_ship = false;

    for (const auto& pos : state.possible_positions) {
        bool has_ship = ship_at(pos, row, col);
        if (has_ship) {
            with_ship = true;
        } else {
            without_ship = true;
        }
        if (with_ship && without_ship) {
            break;
        }
    }

    // branch: Miss
    if (without_ship)  {
        KnowState miss_state = apply_shot(state, row, col, ShotRes::Miss);
        if (!miss_state.possible_positions.empty())  {
            explore(miss_state, depth + 1, order, stats);
        } else  {
            stats.leaves++;
            if (depth + 1 > stats.max_depth)  {
                stats.max_depth = depth + 1;
            }
        }

    }

    // branch: Hit
    if (with_ship)  {
        KnowState hit_state = apply_shot(state, row, col, ShotRes::Hit);
        if (!hit_state.possible_positions.empty())  {
            explore(hit_state, depth + 1, order, stats);
        } else {
            stats.leaves++;
            if (depth + 1 > stats.max_depth)  {
                stats.max_depth = depth + 1;
            }
        }
    }
}


/* Entry point: start from initial knowledge and explore all games. */
TreeStats all_games(const vector<pair<int,int>>& order)  {
    KnowState root = start_state();
    TreeStats stats;
    explore(root, 0, order, stats);
    return stats;
}
