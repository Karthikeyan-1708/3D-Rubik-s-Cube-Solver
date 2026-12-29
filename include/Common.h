#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <string>

enum Face {
    U, D, F, B, L, R
};

struct Edge {
    Face face1;
    int pos1;
    Face face2;
    int pos2;
};

struct Corner {
    Face face1;
    int pos1;
    Face face2;
    int pos2;
    Face face3;
    int pos3;
};

struct EdgeLocation {
    int edgeIndex;
    bool isWhiteOnFirstFace;
};

struct CornerLocation {
    int cornerIndex;
    int whiteFacePos;
};

// Global edge and corner definitions
const Edge DEFAULT_EDGES[12] = {
    // Top Layer Edges (U)
    {U, 7, F, 1},   // UF
    {U, 5, R, 1},   // UR
    {U, 1, B, 1},   // UB
    {U, 3, L, 1},   // UL

    // Bottom Layer Edges (D)
    {D, 1, F, 7},   // DF
    {D, 5, R, 7},   // DR
    {D, 7, B, 7},   // DB
    {D, 3, L, 7},   // DL

    // Middle Layer Edges (E-slice)
    {F, 5, R, 3},   // FR
    {F, 3, L, 5},   // FL
    {B, 3, R, 5},   // BR
    {B, 5, L, 3},   // BL 
};

const Corner DEFAULT_CORNERS[8] = {
    // Top Layer Corners (U)
    {U, 6, F, 0, L, 2},  // UFL
    {U, 8, F, 2, R, 0},  // UFR
    {U, 2, B, 0, R, 2},  // UBR
    {U, 0, B, 2, L, 0},  // UBL

    // Bottom Layer Corners (D)
    {D, 0, F, 6, L, 8},  // DFL
    {D, 2, F, 8, R, 6},  // DFR
    {D, 8, B, 6, R, 8},  // DBR
    {D, 6, B, 8, L, 6}   // DBL
};

#endif // COMMON_H