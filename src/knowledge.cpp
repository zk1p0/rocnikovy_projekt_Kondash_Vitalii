#include "knowledge.h"
#include <cassert>


/*Checking if there is a ship*/
static bool ship_in(const Position& pos, int row, int col) {
    assert(row >= 0 && row < 4);
    assert(col >= 0 && col < 4);

    int id = row * 4 + col;
    ShipCell mask = static_cast<ShipCell>(1u << id);

    bool in_first  = (pos.ship1 & mask) != 0;
    bool in_second = (pos.ship2 & mask) != 0;

    return in_first || in_second;
}

/*basic knowledge.
 There were no shots, so all meanings are probable.
 */
KnowState start_state() {
    KnowState state;
    state.possible_positions = gen_all_location();
    state.history.clear();
    return state;
}

/*updates information after each shot*/
KnowState apply_shot(const KnowState& state, int row, int col, ShotRes res) {
    KnowState next;

    next.history = state.history;
    next.history.push_back(Shot{row, col, res});

    for (const auto& pos : state.possible_positions) {
        bool has_ship = ship_in(pos, row, col);

        bool keep =
            (res == ShotRes::Hit  && has_ship) ||
            (res == ShotRes::Miss && !has_ship);

        if (keep) {
            next.possible_positions.push_back(pos);
        }
    }

    return next;
}