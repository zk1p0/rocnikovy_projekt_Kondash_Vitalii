#include "positions.h"

using namespace std;

/*We are looking for all possible locations for one ship.
 * generates all possible arrangements of two ships.
 */


static int index(int row, int collum)  {
    return row * 4 + collum;
}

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