// TopCrossSolver.h
#ifndef TOP_CROSS_SOLVER_H
#define TOP_CROSS_SOLVER_H

#include <string>
#include <vector>
#include "Cube.h"

class TopCrossSolver {
private:
    Cube& cube;
    const Edge* edges;
    std::vector<std::string> recordedMoves;

    void applyRecordedMove(const std::string& move);
    void applyRecordedSequence(const std::string& seq);

    // Top edge indices in DEFAULT_EDGES: 0=UF, 1=UR, 2=UB, 3=UL
    bool isTopEdgeYellow(int topEdgeIdx) const;
    int countYellowTopEdges() const;
    bool isTopCrossOriented() const;
    void applyFRURPrimeUPrimeFPrime();
    bool isTopEdgeAligned(int topEdgeIdx) const;
    int countAlignedTopEdges() const;
    void applyOrientation();
    void applyUPermClockwise();

public:
    TopCrossSolver(Cube& c, const Edge edgeArray[12] = DEFAULT_EDGES);
    void solveTopCross();
    std::string getMovesString() const;
    void clearMoves();
    void applyUPermCounterClockwise();
    void debugTopEdges() const;
};

#endif // TOP_CROSS_SOLVER_H
