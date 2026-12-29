#ifndef CROSS_SOLVER_H
#define CROSS_SOLVER_H

#include<vector>
#include<string>
#include "Cube.h"

class CrossSolver {
private:
    Cube& cube;
    const Edge* edges;
    std::vector<std::string> recordedMoves;

    void applyRecordedMove(const std::string& move);
    void applyRecordedSequence(const std::string& seq);
    void solveTopLayerEdge(EdgeLocation loc, Face targetFace);
    void solveMiddleLayerEdge(int edgeIdx);

public:
    CrossSolver(Cube& c, const Edge edgeArray[12] = DEFAULT_EDGES);
    void solveCross();
    std::string getMovesString() const;
    void clearMoves();
};

#endif // CROSS_SOLVER_H