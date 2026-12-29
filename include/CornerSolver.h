// CornerSolver.h
#ifndef CORNER_SOLVER_H
#define CORNER_SOLVER_H

#include <string>
#include <vector>
#include "Cube.h"

class CornerSolver {
private:
    Cube& cube;
    const Corner* corners;
    std::vector<std::string> recordedMoves;

    void applyRecordedMove(const std::string& move);
    void applyRecordedSequence(const std::string& seq);
    void extractCornerFromDown(int cornerIdx);
    void alignTopCornerAboveTarget(int currentTopIdx, int targetTopIdx);
    void insertTopCorner(int targetTopIdx, CornerLocation loc);

public:
    CornerSolver(Cube& c, const Corner cornerArray[8] = DEFAULT_CORNERS);
    void solveDownCorners();
    std::string getMovesString() const;
    void clearMoves();
};

#endif // CORNER_SOLVER_H
