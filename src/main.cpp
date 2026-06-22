#include <iostream>
#include <iomanip>
#include <algorithm>
#include "strategy.h"

using namespace std;

void print_result(const string& name, const EvalResult& res) {
    cout << left << setw(20) << name
         << " avg: " << setw(8) << res.average_moves
         << " min: " << setw(4) << res.min_moves
         << " max: " << res.max_moves << endl;
}

int main() {

    cout << "Battleship Strategy Evaluation" << endl << endl;

    //BASELINE STRATEGIES
    Strategy def = default_strategy();
    Strategy snake = snake_strategy();
    Strategy diag = diagonal_strategy();
    Strategy rnd = random_strategy(42);

    cout << "BASELINE STRATEGIES" << endl;

    EvalResult r1 = evaluate_strategy(def);
    EvalResult r2 = evaluate_strategy(snake);
    EvalResult r3 = evaluate_strategy(diag);
    EvalResult r4 = evaluate_strategy(rnd);

    print_result("default", r1);
    print_result("snake", r2);
    print_result("diagonal", r3);
    print_result("random", r4);

    cout << endl;

    //OPTIMIZATION
    cout << "OPTIMIZATION" << endl;

    Strategy optimized = optimize_strategy(def, 5, 300, 1);
    EvalResult opt_res = evaluate_strategy(optimized);

    print_result("optimized", opt_res);

    cout << endl;

    //SUMMARY
    cout << "SUMMARY" << endl;

    cout << "Best baseline avg: " << min({r1.average_moves, r2.average_moves, r3.average_moves, r4.average_moves}) << endl;

    cout << "Optimized avg:     " << opt_res.average_moves << endl;

    if (opt_res.average_moves < min({r1.average_moves, r2.average_moves, r3.average_moves, r4.average_moves})) {
        cout << "Optimization improved strategy" << endl;
        } else {
            cout << "No improvement found (try more iterations)"  << endl;
        }

    return 0;
}