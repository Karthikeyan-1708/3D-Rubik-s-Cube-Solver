#ifndef TOP_CORNER_SOLVER_H
#define TOP_CORNER_SOLVER_H

#include <string>
#include <vector>
#include "Cube.h"

class TopCornerSolver {
private:
    Cube& cube;
    const Corner* corners;
    std::vector<std::string> recordedMoves;

    void applyRecordedMove(const std::string& move);
    void applyRecordedSequence(const std::string& seq);

    // Top corner indices in DEFAULT_CORNERS: 0=UFL, 1=UFR, 2=UBR, 3=UBL
    bool isTopCornerInSlot(int idx) const;
    int countCornersInSlot() const;
    bool isTopCornerYellowUp(int idx) const;
    bool areAllTopCornersSolved() const;

    void applyCornerCycle(); // U R U' L' U R' U' L
    void applyTwist();   // R' D R D'

    void permuteTopCorners();
    void orientTopCorners();

public:
    TopCornerSolver(Cube& c, const Corner cornerArray[8] = DEFAULT_CORNERS);
    void solveTopCorners();
    std::string getMovesString() const;
    void clearMoves();
};

#endif // TOP_CORNER_SOLVER_H
