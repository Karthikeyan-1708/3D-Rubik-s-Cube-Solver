#include "../include/TopCornerSolver.h"
#include <iostream>
#include <sstream>

using namespace std;

TopCornerSolver::TopCornerSolver(Cube& c, const Corner cornerArray[8])
    : cube(c), corners(cornerArray) {}

void TopCornerSolver::applyRecordedMove(const string& move) {
    cube.applyMove(move);
    recordedMoves.push_back(move);
}

void TopCornerSolver::applyRecordedSequence(const string& seq) {
    stringstream ss(seq);
    string move;
    while (ss >> move) {
        applyRecordedMove(move);
    }
}

string TopCornerSolver::getMovesString() const {
    string out;
    for (size_t i = 0; i < recordedMoves.size(); i++) {
        if (i > 0) out += " ";
        out += recordedMoves[i];
    }
    return out;
}

void TopCornerSolver::clearMoves() {
    recordedMoves.clear();
}

bool TopCornerSolver::isTopCornerInSlot(int idx) const{
    if(idx<0 || idx>3) return false;
    const Corner &c=corners[idx];
    //actual colors
    char actual1=cube.getColor(c.face1,c.pos1);
    char actual2=cube.getColor(c.face2,c.pos2);
    char actual3=cube.getColor(c.face3,c.pos3);
    //target colors
    char target1=cube.getColor(c.face1,4);
    char target2=cube.getColor(c.face2,4);
    char target3=cube.getColor(c.face3,4);

    bool hasTarget1 = (actual1 == target1 || actual2 == target1 || actual3 == target1);
    bool hasTarget2 = (actual1 == target2 || actual2 == target2 || actual3 == target2);
    bool hasTarget3 = (actual1 == target3 || actual2 == target3 || actual3 == target3);

    return hasTarget1 && hasTarget2 && hasTarget3;
}
int TopCornerSolver::countCornersInSlot() const{
    int count=0;
    for(int i=0;i<4;i++){
        if(isTopCornerInSlot(i)){
            count++;
        }
    }
    return count;
}
bool TopCornerSolver::isTopCornerYellowUp(int idx) const{
    if(idx<0 || idx>3) return false;
    return cube.getColor(corners[idx].face1,corners[idx].pos1)=='Y';
}
bool TopCornerSolver::areAllTopCornersSolved() const{
    for(int i=0;i<4;i++){
        if(!isTopCornerInSlot(i) || !isTopCornerYellowUp(i)){
            return false;
        }
    }
    return true;
}

void TopCornerSolver::applyCornerCycle(){
    applyRecordedSequence("U R U' L' U R' U' L");
}

void TopCornerSolver::applyTwist(){
    applyRecordedSequence("R' D R D'");
}

void TopCornerSolver::permuteTopCorners(){
    int guard=0;
    while(countCornersInSlot()<4 && guard++<15){
        int correctSlot=-1;
        int inSlot=0;
        for(int i=0;i<4;i++){
            if(isTopCornerInSlot(i)){
                correctSlot=i;
                inSlot++;
            }
        }
        if(inSlot==1){
            int uTurnsToUFR=0;
            if(correctSlot==0) uTurnsToUFR=3;
            else if(correctSlot==2) uTurnsToUFR=1;
            else if(correctSlot==3) uTurnsToUFR=2;
            //Moving correctly permuted piece to UFR
            for(int i=0;i<uTurnsToUFR;i++){
                applyRecordedSequence("U");
            }
            applyCornerCycle();
            //Reversing U s
            int undoTurns=(4-uTurnsToUFR)%4;
            for(int i=0;i<undoTurns;i++){
                applyRecordedSequence("U");
            }
        }
        else{
            applyCornerCycle();
        }
    }
    //inSlot=0 or 2
    if (countCornersInSlot() < 4) {
        cout << "WARNING: Top corners did not finish permuting within guard limit." << endl;
    }
}
void TopCornerSolver::orientTopCorners(){
    int guard=0;
    for(int step=0;step<4;step++){
        int twistGuard=0;
        while(!isTopCornerYellowUp(1) && twistGuard++<6 && guard++<32){
            applyTwist();
        }
        if(step<3){
            applyRecordedSequence("U");
        }
    }
    int alignTurns=0;
    while(!areAllTopCornersSolved() && alignTurns++<4){
        applyRecordedSequence("U");
    }
    if (!areAllTopCornersSolved()) {
        cout << "WARNING: Top corners did not finish orienting within guard limit." << endl;
    }
}

void TopCornerSolver::solveTopCorners(){
    permuteTopCorners();
    if(countCornersInSlot()==4){
        orientTopCorners();
    }
}