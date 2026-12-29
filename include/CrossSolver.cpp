#include "../include/CrossSolver.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

CrossSolver::CrossSolver(Cube& c, const Edge edgeArray[12]) : cube(c), edges(edgeArray) {}

void CrossSolver::applyRecordedMove(const string& move) {
    cube.applyMove(move);
    recordedMoves.push_back(move);
}

void CrossSolver::applyRecordedSequence(const string& seq) {
    stringstream ss(seq);
    string move;
    while (ss >> move) {
        applyRecordedMove(move);
    }
}

string CrossSolver::getMovesString() const {
    string out;
    for (size_t i = 0; i < recordedMoves.size(); i++) {
        if (i > 0) out += " ";
        out += recordedMoves[i];
    }
    return out;
}

void CrossSolver::clearMoves() {
    recordedMoves.clear();
}

void CrossSolver::solveTopLayerEdge(EdgeLocation loc, Face targetFace) {
    // Implementation for solving top layer edge
    int currentSlot=loc.edgeIndex;
    bool isWhiteOnU=loc.isWhiteOnFirstFace;

    int targetSlot=0;
    if(targetFace==F) targetSlot=0;
    else if(targetFace==R) targetSlot=1;
    else if(targetFace==B) targetSlot=2;
    else if(targetFace==L) targetSlot=3;

    int diff=(currentSlot-targetSlot+4)%4;
    if(diff==1) applyRecordedSequence("U");
    else if(diff==2) applyRecordedSequence("U2");
    else if(diff==3) applyRecordedSequence("U'");

    if(targetFace==F){
        if(isWhiteOnU) applyRecordedSequence("F2");
        else applyRecordedSequence("U' R' F R");
    }

    else if(targetFace==R){
        if(isWhiteOnU) applyRecordedSequence("R2");
        else applyRecordedSequence("U' B' R B");
    }

    else if(targetFace==B){
        if(isWhiteOnU) applyRecordedSequence("B2");
        else applyRecordedSequence("U' L' B L");
    }

    else if(targetFace==L){
        if(isWhiteOnU) applyRecordedSequence("L2");
        else applyRecordedSequence("U' F' L F");
    }
}

void CrossSolver::solveMiddleLayerEdge(int edgeIdx) {
    // Implementation for solving middle layer edge
    if(edgeIdx==8){
        applyRecordedSequence("R U R'");
    }
    else if(edgeIdx==9){
        applyRecordedSequence("L' U L");
    }
    else if(edgeIdx==10){
        applyRecordedSequence("R' U' R");
    }
    else if(edgeIdx==11){
        applyRecordedSequence("L U L'");
    }
}

void CrossSolver::solveCross() {
    // Implementation for solving the cross
    cout << "\n========== CUBE STATE ==========\n";
    cout << cube.getStateString() << endl;

    cout << "\n========== EDGE POSITIONS ==========\n";

    for (int i = 0; i < 12; i++) {
        cout << i << ": "
             << cube.getColor(edges[i].face1, edges[i].pos1)
             << cube.getColor(edges[i].face2, edges[i].pos2)
             << endl;
    }
    const Face crossFaces[4] = {F, R, B, L};
    for(int i=0;i<4;i++){
        Face targetFace = crossFaces[i];
        char sideColor = cube.getColor(targetFace,4);
        int guard=0;
        while(!cube.isCrossEdgeSolved(targetFace) && guard++<16){
            EdgeLocation loc= cube.findEdge(edges,'W',sideColor);
            if (loc.edgeIndex == -1) {
                cout << "ERROR: Could not find edge!" << endl;
                return;
            }
            //TopLayer
            if(loc.edgeIndex>=0 && loc.edgeIndex<=3){
                solveTopLayerEdge(loc,targetFace);
            }
            //MiddleLayer
            else if(loc.edgeIndex>=8 && loc.edgeIndex<=11){
                solveMiddleLayerEdge(loc.edgeIndex);
                loc=cube.findEdge(edges,'W',sideColor);
                cout << "After extraction: "<< loc.edgeIndex << endl;
            
            if(loc.edgeIndex == -1) {
                cout << "ERROR: Edge not found!" << endl;
                return;
            }
                if(loc.edgeIndex>=0 && loc.edgeIndex<=3){
                    solveTopLayerEdge(loc,targetFace);
                }
            }
            //BottomLayer
            else if(loc.edgeIndex>=4 && loc.edgeIndex<=7){
                if(loc.edgeIndex==4){
                    applyRecordedSequence("F2");
                }
                else if(loc.edgeIndex==5){
                    applyRecordedSequence("R2");
                }
                else if(loc.edgeIndex==6){
                    applyRecordedSequence("B2");
                }
                else if(loc.edgeIndex==7){
                    applyRecordedSequence("L2");   
                }
            }
        }
    }
}