#include "../include/TopCrossSolver.h"
#include <iostream>
#include <sstream>

using namespace std;

TopCrossSolver::TopCrossSolver(Cube& c, const Edge edgeArray[12])
    : cube(c), edges(edgeArray) {}

void TopCrossSolver::applyRecordedMove(const string& move) {
    cube.applyMove(move);
    recordedMoves.push_back(move);
}

void TopCrossSolver::applyRecordedSequence(const string& seq) {
    stringstream ss(seq);
    string move;
    while (ss >> move) {
        applyRecordedMove(move);
    }
}

string TopCrossSolver::getMovesString() const {
    string out;
    for (size_t i = 0; i < recordedMoves.size(); i++) {
        if (i > 0) out += " ";
        out += recordedMoves[i];
    }
    return out;
}

void TopCrossSolver::clearMoves() {
    recordedMoves.clear();
}

bool TopCrossSolver::isTopEdgeYellow(int topEdgeIdx) const {
    if (topEdgeIdx < 0 || topEdgeIdx > 3) return false;
    return cube.getColor(edges[topEdgeIdx].face1,edges[topEdgeIdx].pos1) == 'Y';
}

int TopCrossSolver::countYellowTopEdges() const {
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (isTopEdgeYellow(i)) {
            count++;
        }
    }
    return count;

}
bool TopCrossSolver::isTopCrossOriented() const {
    return countYellowTopEdges() == 4;
}

void TopCrossSolver::applyFRURPrimeUPrimeFPrime() {
    applyRecordedSequence("F R U R' U' F'");
}

bool TopCrossSolver::isTopEdgeAligned(int topEdgeIdx) const{
    if (topEdgeIdx < 0 || topEdgeIdx > 3) return false;
    return cube.getColor(edges[topEdgeIdx].face2,edges[topEdgeIdx].pos2)==cube.getColor(edges[topEdgeIdx].face2,4);
}

int TopCrossSolver::countAlignedTopEdges() const{
    int count=0;
    for(int i=0;i<4;i++){
        count+=isTopEdgeAligned(i);
    }
    return count;
}

void TopCrossSolver::applyOrientation(){
    applyRecordedSequence("R U R' U R U2 R'");
}

void TopCrossSolver::applyUPermClockwise() {
    applyRecordedSequence("R U' R U R U R U' R' U' R2");
}

/*void TopCrossSolver::applyUPermCounterClockwise() {
    applyRecordedSequence("R2 U R U R' U' R' U' R' U R'");
}*/

void TopCrossSolver::debugTopEdges() const {

    cout << "\n===== TOP EDGE DEBUG =====\n";

    for (int i = 0; i < 4; i++) {

        cout << i << " : ";

        cout << cube.getColor(edges[i].face1, edges[i].pos1);
        cout << cube.getColor(edges[i].face2, edges[i].pos2);

        cout << " | Centre: ";
        cout << cube.getColor(edges[i].face2, 4);

        cout << " | Aligned: ";
        cout << (isTopEdgeAligned(i) ? "YES" : "NO");

        cout << endl;
    }

    cout << "Yellow edges: "
         << countYellowTopEdges() << endl;

    cout << "Aligned edges: "
         << countAlignedTopEdges() << endl;
}

void TopCrossSolver::solveTopCross(){
    int guard = 0;
    while(!isTopCrossOriented() && guard++ < 8){
        int yellowCount = countYellowTopEdges();
        //Case 1 : Single Centre Yellow
        if(yellowCount == 0){
            applyFRURPrimeUPrimeFPrime();
        }
        else if(yellowCount == 2){
            bool uf=isTopEdgeYellow(0);
            bool ur=isTopEdgeYellow(1);
            bool ub=isTopEdgeYellow(2);
            bool ul=isTopEdgeYellow(3);
            //Case 2 : Horizontal Line Case
            if(uf && ub || ur && ul){
                if(uf && ub){
                    applyRecordedSequence("U");
                }
                applyFRURPrimeUPrimeFPrime();
            }
            //Case 3 : 'L' Shaped Yellow
            //Oriente the L to be at UB and UL
            else{
                int turns=0;
                while(!(isTopEdgeYellow(2) && isTopEdgeYellow(3)) && turns++ < 4){
                    applyRecordedSequence("U");
                }
                if (isTopEdgeYellow(2) && isTopEdgeYellow(3)) {
                    applyFRURPrimeUPrimeFPrime();
                }
            }
        }
        else if (yellowCount == 4) {
            // All 4 yellow stickers are on top; break to verify/align
            break;
        }
        else {
            // Odd yellowCount (1 or 3) is impossible on a valid 3x3 cube
            cout << "ERROR: Invalid yellow top-edge count: " << yellowCount << endl;
            return;
        }
    }
    if(!isTopCrossOriented()){
        cout << "WARNING: Top cross did not finish within guard limit." << endl;
        return;
    }

    //Orientation of the incorrectly positioned pieces
    /*guard=0;
    while(countAlignedTopEdges()<4 && guard++<12){
        int bestMatches=-1;
        int bestUTurns=0;
        Cube probe = cube;

        for (int uTurns = 0; uTurns < 4; uTurns++) {
            int matches = 0;
            for (int i = 0; i < 4; i++) {
                if (probe.getColor(edges[i].face2, edges[i].pos2) ==
                    probe.getColor(edges[i].face2, 4)) {
                    matches++;
                }
            }
            if (matches > bestMatches) {
                bestMatches = matches;
                bestUTurns = uTurns;
            }
            if (matches == 4) break;
            probe.applyMove("U");
        }
        //Returning to the orientation with maximum matches
        if (bestUTurns == 1) applyRecordedSequence("U");
        else if (bestUTurns == 2) applyRecordedSequence("U2");
        else if (bestUTurns == 3) applyRecordedSequence("U'");
        
        //Yellow Cross Solved Case
        if(countAlignedTopEdges()==4){
            return;
        }
        int aligned = countAlignedTopEdges();
        if (aligned == 1) {
            // Anchor a single matched edge at UB (2)
            int turns = 0;
            while (!isTopEdgeAligned(2) && turns++ < 4) {
                applyRecordedSequence("U");
            }
            if (isTopEdgeAligned(2)) {
                applyUPermClockwise(); // Replace with your verified 3-cycle helper
            }
            else {
                cout << "Setup failed: could not anchor matched edge at UB (2)\n";
            }
        }
        //Any 2 pieces are alone in the correct orientation
        //Move the correctly oriented pieces to UR and UB
        if(aligned==2){
            int turns = 0;
            while (!isTopEdgeAligned(2) && turns++ < 4) {
                applyRecordedSequence("U");
            }
            if (isTopEdgeAligned(2)) {
                applyUPermClockwise();
            } else {
                cout << "Setup failed: could not anchor edge at UB (2)\n";
            }
        }
        else if (aligned == 0) {
            applyUPermClockwise();
        }
        if (guard <= 4) {
            //Performing "R U R' U R U2 R'"
            applyOrientation();
        } else {
            //Performing UPerm
            applyUPermClockwise();
        }
    }*/
    /*guard = 0;
    while (countAlignedTopEdges() < 4 && guard++ < 12) {
        // 1. Rotate U to maximize currently aligned edges
        int bestMatches = -1;
        int bestUTurns = 0;
        Cube probe = cube;
        for (int uTurns = 0; uTurns < 4; uTurns++) {
            int matches = 0;
            for (int i = 0; i < 4; i++) {
                if (probe.getColor(edges[i].face2, edges[i].pos2) == probe.getColor(edges[i].face2, 4)) {
                    matches++;
                }
            }
            if (matches > bestMatches) {
                bestMatches = matches;
                bestUTurns = uTurns;
            }
            if (matches == 4) break;
            probe.applyMove("U");
        }

        if (bestUTurns == 1) applyRecordedSequence("U");
        else if (bestUTurns == 2) applyRecordedSequence("U2");
        else if (bestUTurns == 3) applyRecordedSequence("U'");

        int aligned = countAlignedTopEdges();
        if (aligned == 4) break;

        if (aligned == 2) {
            bool uf = isTopEdgeAligned(0);
            bool ur = isTopEdgeAligned(1);
            bool ub = isTopEdgeAligned(2);
            bool ul = isTopEdgeAligned(3);

            if ((uf && ub) || (ur && ul)) {
                // Opposite edges matched: apply Sune from any angle to convert into adjacent edges
                applyOrientation();
            } else {
                // Adjacent edges matched: position the two matched edges at UB (2) and UR (1)
                int turns = 0;
                while (!(isTopEdgeAligned(2) && isTopEdgeAligned(3)) && turns++ < 4) {
                    applyRecordedSequence("U");
                }
                applyOrientation();
            }
        } else {
            // Fallback for 0 or 1 matches (if reachable on custom cube states)
            applyOrientation();
        }
        if (countAlignedTopEdges() < 4) {
            cout << "WARNING: Top cross edges did not finish aligning within guard limit." << endl;
        }
    }*/
    
    guard = 0;
    while (countAlignedTopEdges() < 4 && guard++ < 8) {
        // 1. Check if a simple U turn already solves all 4 edges
        bool solvedWithU = false;
        for (int uTurns = 0; uTurns < 4; uTurns++) {
            Cube probe = cube;
            for (int t = 0; t < uTurns; t++) probe.applyMove("U");

            int matches = 0;
            for (int i = 0; i < 4; i++) {
                if (probe.getColor(edges[i].face2, edges[i].pos2) == probe.getColor(edges[i].face2, 4)) {
                    matches++;
                }
            }
            if (matches == 4) {
                if (uTurns == 1) applyRecordedSequence("U");
                else if (uTurns == 2) applyRecordedSequence("U2");
                else if (uTurns == 3) applyRecordedSequence("U'");
                solvedWithU = true;
                break;
            }
        }
        if (solvedWithU) break;

        // 2. Check if any U-turn setup + Sune (R U R' U R U2 R') + U-alignment solves all 4 edges (Adjacent case)
        int winningSetupU = -1;
        for (int uTurns = 0; uTurns < 4; uTurns++) {
            Cube probe = cube;
            for (int t = 0; t < uTurns; t++) probe.applyMove("U");

            // Simulate Sune
            probe.applyMove("R"); probe.applyMove("U"); probe.applyMove("R'");
            probe.applyMove("U"); probe.applyMove("R"); probe.applyMove("U2");
            probe.applyMove("R'");

            // Check if any U rotation now aligns all 4 edges
            for (int postU = 0; postU < 4; postU++) {
                int matches = 0;
                for (int i = 0; i < 4; i++) {
                    if (probe.getColor(edges[i].face2, edges[i].pos2) == probe.getColor(edges[i].face2, 4)) {
                        matches++;
                    }
                }
                if (matches == 4) {
                    winningSetupU = uTurns;
                    break;
                }
                probe.applyMove("U");
            }
            if (winningSetupU != -1) break;
        }

        if (winningSetupU != -1) {
            // Adjacent case: apply exact winning U setup + Sune (next loop iteration does final U align)
            if (winningSetupU == 1) applyRecordedSequence("U");
            else if (winningSetupU == 2) applyRecordedSequence("U2");
            else if (winningSetupU == 3) applyRecordedSequence("U'");
            applyOrientation();
        } else {
            // Opposite edges case: apply Sune from current angle to convert into adjacent edges
            applyOrientation();
        }
    }

    if (countAlignedTopEdges() < 4) {
        cout << "WARNING: Top cross edges did not finish aligning within guard limit." << endl;
    }
}
