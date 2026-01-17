#include "positions.h"
#include <iostream>

using namespace std;

/*We are looking for all possible locations for one ship.
 * generates all possible positions of two ships.
 */


static int index(int row, int collum)  {
    return row * 4 + collum;
}


/* Constructs a bitmask of a ship of length 3 that starts
   at the cell (row, collum) and moves either rowwise or columnwise.
*/
static ShipCell pos(int row, int collum, bool in_rows)  {
    ShipCell cell = 0;
    for (int i = 0; i < 3; i++)  {
          int r = row + (in_rows ? 0 : i);
          int c = collum + (in_rows ? i : 0);
          int id = index(r, c);
          cell |= static_cast<ShipCell> (1 << id);
    }
    return cell;
}


/*Generates all positions of one ship of length 3 on a 4x4 field.*/
vector <ShipCell> gen_location()  {
    vector <ShipCell> ships;

    for (int r = 0; r < 4; r++)  {
      for (int c = 0; c <= 1; c++)  {
          ships.push_back(pos(r, c, true));
      }
    }

    for (int c = 0; c < 4; c++)  {
      for (int r = 0; r <= 1; r++)  {
        ships.push_back(pos(r, c, false));
        }
    }


    return ships;
}


/*Generates all possible pairs of ships*/
vector <Position> gen_all_location()  {
    vector <Position> positions;

    vector <ShipCell> ships = gen_location();
    int n = static_cast<int> (ships.size());

    for (int i = 0; i < n; i++)  {
        for (int j = i+1; j < n; j++)  {
            ShipCell s1 = ships[i];
            ShipCell s2 = ships[j];

            if ((s1 & s2) == 0)  {
                positions.push_back(Position{s1, s2});
            }
        }
    }

    return positions;
}

void print_position(const Position& pos) {
    ShipCell s1 = pos.ship1;
    ShipCell s2 = pos.ship2;

    for (int r = 0; r < 4; r++)  {
        for (int c = 0; c < 4; c++)  {
            int id = index(r, c);
            bool first = (s1 & (static_cast<ShipCell>(1u << id))) != 0;
            bool second = (s2 & (static_cast<ShipCell>(1u << id))) != 0;

            char ch = '.';
            if (first && !second) ch = 'A';
            else if (!first && second) ch = 'B';

            cout << ch << ' ';
        }
        cout << endl;
    }


}
