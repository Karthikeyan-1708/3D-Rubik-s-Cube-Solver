#include "../include/MiddleLayerSolver.h"
#include <iostream>
#include <sstream>

using namespace std;

MiddleLayerSolver::MiddleLayerSolver(Cube& c, const Edge edgeArray[12])
    : cube(c), edges(edgeArray) {}

void MiddleLayerSolver::applyRecordedMove(const string& move) {
    cube.applyMove(move);
    recordedMoves.push_back(move);
}

void MiddleLayerSolver::applyRecordedSequence(const string& seq) {
    stringstream ss(seq);
    string move;
    while (ss >> move) {
        applyRecordedMove(move);
    }
}

string MiddleLayerSolver::getMovesString() const {
    string out;
    for (size_t i = 0; i < recordedMoves.size(); i++) {
        if (i > 0) out += " ";
        out += recordedMoves[i];
    }
    return out;
}

void MiddleLayerSolver::clearMoves() {
    recordedMoves.clear();
}

bool MiddleLayerSolver::isMiddleEdgeSolved(int edgeIdx) const {
    if(edgeIdx<8 || edgeIdx>11) return false;
    const Edge& edge = edges[edgeIdx];
    char color1 = cube.getColor(edge.face1, edge.pos1);
    char color2 = cube.getColor(edge.face2, edge.pos2);
    return color1 == cube.getColor(edge.face1, 4) && color2 == cube.getColor(edge.face2, 4);
}

int MiddleLayerSolver::getTopEdgeSlot(Face sideFace) const{
    if(sideFace==F) return 0;
    if(sideFace==R) return 1;
    if(sideFace==B) return 2;
    return 3;
}

void MiddleLayerSolver::alignTopEdgeToSideCenter(int currentTopSlot, Face sideFace){
    int targetSlot=getTopEdgeSlot(sideFace);
    int diff=(currentTopSlot-targetSlot+4)%4;
    if(diff==1) applyRecordedSequence("U");
    else if(diff==2) applyRecordedSequence("U2");
    else if(diff==3) applyRecordedSequence("U'");
}

void MiddleLayerSolver::extractMiddleEdge(int edgeIdx){
    if(edgeIdx==8) applyRecordedSequence("U R U' R' U' F' U F");
    else if(edgeIdx==9) applyRecordedSequence("U' L' U L U F U' F'");
    else if(edgeIdx==10) applyRecordedSequence("U' R' U R U B U' B'");
    else if(edgeIdx==11) applyRecordedSequence("U L U' L' U' B' U B");
}

void MiddleLayerSolver::insertFromFront(Face sideFace, char topColor){
    char rightColor=cube.getColor(R,4);
    char leftColor=cube.getColor(L,4);
    if(sideFace==F){
        if(topColor==rightColor) applyRecordedSequence("U R U' R' U' F' U F");
        else if(topColor==leftColor) applyRecordedSequence("U' L' U L U F U' F'");
    }
}
void MiddleLayerSolver::insertFromRight(Face sideFace, char topColor){
    char backColor  = cube.getColor(B, 4);
    char frontColor = cube.getColor(F, 4);
    if(sideFace==R){
        if(topColor==frontColor) applyRecordedSequence("U' F' U F U R U' R'");
        else if(topColor==backColor) applyRecordedSequence("U B U' B' U' R' U R");
    }
}
void MiddleLayerSolver::insertFromBack(Face sideFace, char topColor){
    char leftColor  = cube.getColor(L, 4);
    char rightColor = cube.getColor(R, 4);
    if(sideFace==B){
        if(topColor==leftColor) applyRecordedSequence("U L U' L' U' B' U B");
        else if(topColor==rightColor) applyRecordedSequence("U' R' U R U B U' B'");
    }
}
void MiddleLayerSolver::insertFromLeft(Face sideFace, char topColor){
    char frontColor = cube.getColor(F, 4);
    char backColor  = cube.getColor(B, 4);
    if(sideFace==L){
        if(topColor==frontColor) applyRecordedSequence("U F U' F' U' L' U L");
        else if(topColor==backColor) applyRecordedSequence("U' B' U B U L U' L'");
    }
}

void MiddleLayerSolver::solveMiddleLayer(){
    for(int i=8;i<=11;i++){
        const Edge& edge=edges[i];
        char c1=cube.getColor(edge.face1,4);
        char c2=cube.getColor(edge.face2,4);
        int guard=0;
        while(!isMiddleEdgeSolved(i) && guard++<16){
            EdgeLocation loc=cube.findEdge(edges,c1,c2);
            if(loc.edgeIndex==-1){
                cout << "ERROR: Could not find middle edge (" << c1 << c2<< ") for edgeIdx=" << i << endl;
                return;
            }
            if(loc.edgeIndex>=8 && loc.edgeIndex<=11){
                extractMiddleEdge(loc.edgeIndex);
                continue;
            }
            if(loc.edgeIndex>=0 && loc.edgeIndex<=3){
                Face sideFace=edges[loc.edgeIndex].face2;
                char sideSticker=cube.getColor(edges[loc.edgeIndex].face2,edges[loc.edgeIndex].pos2);
                int turns=0;
                while(cube.getColor(edges[loc.edgeIndex].face2,edges[loc.edgeIndex].pos2)!=cube.getColor(edges[loc.edgeIndex].face2,4) && turns++<4){
                    applyRecordedSequence("U");
                    loc=cube.findEdge(edges,c1,c2);
                    if(loc.edgeIndex<0 || loc.edgeIndex>3) break;
                }
                if(loc.edgeIndex>=0 && loc.edgeIndex<=3){
                    sideFace=edges[loc.edgeIndex].face2;
                    char topColor=cube.getColor(edges[loc.edgeIndex].face1,edges[loc.edgeIndex].pos1);
                    if(sideFace==F) insertFromFront(sideFace,topColor);
                    else if(sideFace==R) insertFromRight(sideFace,topColor);
                    else if(sideFace==B) insertFromBack(sideFace,topColor);
                    else if(sideFace==L) insertFromLeft(sideFace,topColor);
                }               
            }
        }
    }
}