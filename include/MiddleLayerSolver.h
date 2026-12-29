// MiddleLayerSolver.h
#ifndef MIDDLE_LAYER_SOLVER_H
#define MIDDLE_LAYER_SOLVER_H

#include <string>
#include <vector>
#include "Cube.h"

class MiddleLayerSolver {
private:
    Cube& cube;
    const Edge* edges;
    std::vector<std::string> recordedMoves;

    void applyRecordedMove(const std::string& move);
    void applyRecordedSequence(const std::string& seq);

    bool isMiddleEdgeSolved(int edgeIdx) const;
    int getTopEdgeSlot(Face sideFace) const;
    void alignTopEdgeToSideCenter(int currentTopSlot, Face sideFace);
    void extractMiddleEdge(int edgeIdx);
    void insertFromFront(Face sideFace, char topColor);
    void insertFromRight(Face sideFace, char topColor);
    void insertFromBack(Face sideFace, char topColor);
    void insertFromLeft(Face sideFace, char topColor);

public:
    MiddleLayerSolver(Cube& c, const Edge edgeArray[12] = DEFAULT_EDGES);
    void solveMiddleLayer();
    std::string getMovesString() const;
    void clearMoves();
};

#endif // MIDDLE_LAYER_SOLVER_H
