#ifndef CUBE_H
#define CUBE_H

#include "Common.h"

class Cube {
private:
    char cube[6][9];

    void rotateClockwise(Face face);
    void rotateCounterClockwise(Face face);

public:
    Cube();

    // Display & Input
    void displayFaceRow(const char cube[6][9], int faceIdx, int row) const;
    void printEmptyRow() const;
    void display() const;
    bool isValidColor(char color) const;
    void inputCube();

    // Face rotations
    void rightRotate(bool isReverse);
    void leftRotate(bool isReverse);
    void upRotate(bool isReverse);
    void downRotate(bool isReverse);
    void frontRotate(bool isReverse);
    void backRotate(bool isReverse);

    // Moves and solver helpers
    void applyMove(const std::string& move);
    void applyMoveSequence(const std::string& seq);
    char getColor(Face f, int pos) const;
    bool isCrossEdgeSolved(Face sideFace) const;
    EdgeLocation findEdge(const Edge edges[12], char color1, char color2) const;
    std::string getStateString() const;
    bool isDownCornerSolved(int dCornerIdx) const;
    CornerLocation findCorner(const Corner corners[8], char c1, char c2, char c3) const;
    void debugCorners() const;
    bool setStateString(const std::string& state);
};

#endif // CUBE_H