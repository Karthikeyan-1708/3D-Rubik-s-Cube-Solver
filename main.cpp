#include <iostream>
#include "include/CrossSolver.h"

using namespace std;

int main() {
    Cube cube;

    cout << "=== Initial Solved Cube State ===" << endl;
    cube.display();

    cout << "\nScrambling cube with: R U F2 D L2 B2 R' U2..." << endl;
    cube.applyMoveSequence("R U F2 D L2 B2 R' U2");
    cube.display();
    return 0;
}