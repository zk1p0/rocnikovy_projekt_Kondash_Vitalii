#include <iostream>
#include "tree.h"

using namespace std;


int main()  {
    auto order = def_order();
    TreeStats stats = all_games(order);

    cout << "All games statistics:\n";
    cout << "  nodes:      " << stats.nodes << "\n";
    cout << "  leaves:     " << stats.leaves << "\n";
    cout << "  max depth:  " << stats.max_depth << "\n";

    return 0;
}