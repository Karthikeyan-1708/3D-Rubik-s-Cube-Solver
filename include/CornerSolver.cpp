#include "../include/CornerSolver.h"
#include<iostream>
#include <sstream>

using namespace std;

CornerSolver::CornerSolver(Cube& c, const Corner cornerArray[8]) : cube(c), corners(cornerArray) {}

void CornerSolver::applyRecordedMove(const std::string& move){
    cube.applyMove(move);
    recordedMoves.push_back(move);
}

void CornerSolver::applyRecordedSequence(const std::string& seq){
    stringstream ss(seq);
    string move;
    while (ss >> move) {
        applyRecordedMove(move);
    }
}

std::string CornerSolver::getMovesString() const{
    string out;
    for (size_t i = 0; i < recordedMoves.size(); i++) {
        if (i > 0) out += " ";
        out += recordedMoves[i];
    }
    return out;
}
void CornerSolver::clearMoves(){
    recordedMoves.clear();
}

void CornerSolver::extractCornerFromDown(int cornerIdx){
    if(cornerIdx==4) applyRecordedSequence("L' U' L");
    else if(cornerIdx==5) applyRecordedSequence("R U R'");
    else if(cornerIdx==6) applyRecordedSequence("R' U' R");
    else if(cornerIdx==7) applyRecordedSequence("L U L'");
}
void CornerSolver::alignTopCornerAboveTarget(int currentTopIdx, int targetTopIdx){
    int diff=(currentTopIdx-targetTopIdx+4)%4;
    if(diff==1) applyRecordedSequence("U");
    else if(diff==2) applyRecordedSequence("U2");
    else if(diff==3) applyRecordedSequence("U'");
}
void CornerSolver::insertTopCorner(int targetTopIdx, CornerLocation loc){
    if(loc.whiteFacePos==0){
        if(targetTopIdx==0) applyRecordedSequence("L' U2 L U L' U' L");
        else if(targetTopIdx==1) applyRecordedSequence("R U2 R' U' R U R'");
        else if(targetTopIdx==2) applyRecordedSequence("R' U2 R U R' U' R");
        else if(targetTopIdx==3) applyRecordedSequence("L U2 L' U' L U L'");
        return;
    }
    if(targetTopIdx==0){
        if(corners[targetTopIdx].face2==F && loc.whiteFacePos==1) applyRecordedSequence("F U F'");
        else applyRecordedSequence("L' U' L");
    }
    else if(targetTopIdx==1){
        if(corners[targetTopIdx].face2==F && loc.whiteFacePos==1) applyRecordedSequence("F' U' F");
        else applyRecordedSequence("R U R'");
    }
    else if(targetTopIdx==2){
        if(corners[targetTopIdx].face2==B && loc.whiteFacePos==1) applyRecordedSequence("B U B'");
        else applyRecordedSequence("R' U' R");
    }
    else if(targetTopIdx==3){
        if(corners[targetTopIdx].face2==B && loc.whiteFacePos==1) applyRecordedSequence("B' U' B");
        else applyRecordedSequence("L U L'");
    }
}

void CornerSolver::solveDownCorners(){
    for(int dIdx=4;dIdx<8;dIdx++){
        int targetTopIdx=dIdx-4;
        const Corner& c=corners[dIdx];
        char c1=cube.getColor(c.face1,4);
        char c2=cube.getColor(c.face2,4);
        char c3=cube.getColor(c.face3,4);
        int guard=0;
        while(!cube.isDownCornerSolved(dIdx) && guard++<12){
            CornerLocation loc=cube.findCorner(corners,c1,c2,c3);
            if (loc.cornerIndex == -1) {
                cout << "ERROR: Could not find corner (" << c1 << c2 << c3<< ") for dIdx=" << dIdx << endl;
                return;
            }
            if(loc.cornerIndex>=4){
                extractCornerFromDown(loc.cornerIndex);
            }
            else{
                alignTopCornerAboveTarget(loc.cornerIndex,targetTopIdx);
                CornerLocation newLoc=cube.findCorner(corners,c1,c2,c3);
                insertTopCorner(targetTopIdx,newLoc);
            }
        }
    }
}