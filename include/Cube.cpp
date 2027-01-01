#include "../include/Cube.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cctype>

using namespace std;

void Cube::rotateClockwise(Face face) { 
    char temp[9];
    for (int i = 0; i < 9; i++) temp[i] = cube[face][i];

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            cube[face][c * 3 + (2 - r)] = temp[r * 3 + c];
        }
    }
}

void Cube::rotateCounterClockwise(Face face) { 
    char temp[9];
    for (int i = 0; i < 9; i++) temp[i] = cube[face][i];

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            cube[face][(2 - c) * 3 + r] = temp[r * 3 + c];
        }
    }
}

Cube::Cube() {
    for (int i = 0; i < 9; i++) {
        cube[U][i] = 'Y';
        cube[D][i] = 'W';
        cube[F][i] = 'G';
        cube[B][i] = 'B';
        cube[L][i] = 'R';
        cube[R][i] = 'O';
    }
}

void Cube::displayFaceRow(const char cube[6][9], int faceIdx, int row) const {
    for (int col = 0; col < 3; col++) {
        cout << setw(2) << cube[faceIdx][row * 3 + col] << " ";
    }
}

void Cube::printEmptyRow() const {
    cout << "        ";
}

void Cube::display() const {
    for (int r = 0; r < 3; r++) {
        printEmptyRow();
        displayFaceRow(cube, 0, r);
        cout << "\n";
    }
    cout << "\n";

    for (int r = 0; r < 3; r++) {
        displayFaceRow(cube, 4, r);
        displayFaceRow(cube, 2, r);
        displayFaceRow(cube, 5, r);
        displayFaceRow(cube, 3, r);
        cout << "\n";
    }
    cout << "\n";

    for (int r = 0; r < 3; r++) {
        printEmptyRow();
        displayFaceRow(cube, 1, r);
        cout << "\n";
    }
}

void Cube::rightRotate(bool isReverse) {
    if (!isReverse) {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            int idx_u = 2 + 3 * i;
            int idx_b = 6 - 3 * i;
            temp[i] = cube[U][idx_u];
            cube[U][idx_u] = cube[F][idx_u];
            cube[F][idx_u] = cube[D][idx_u];
            cube[D][idx_u] = cube[B][idx_b];
            cube[B][idx_b] = temp[i];
        }
        rotateClockwise(R);
    } else {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            int idx_u = 2 + 3 * i;
            int idx_b = 6 - 3 * i;
            temp[i] = cube[U][idx_u];
            cube[U][idx_u] = cube[B][idx_b];
            cube[B][idx_b] = cube[D][idx_u];
            cube[D][idx_u] = cube[F][idx_u];
            cube[F][idx_u] = temp[i];
        }
        rotateCounterClockwise(R);
    }
}

void Cube::leftRotate(bool isReverse) {
    if (!isReverse) {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            int idx_u = 3 * i;
            int idx_b = 8 - 3 * i;
            temp[i] = cube[U][idx_u];
            cube[U][idx_u] = cube[B][idx_b];
            cube[B][idx_b] = cube[D][idx_u];
            cube[D][idx_u] = cube[F][idx_u];
            cube[F][idx_u] = temp[i];
        }
        rotateClockwise(L);
    } else {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            int idx_u = 3 * i;
            int idx_b = 8 - 3 * i;
            temp[i] = cube[U][idx_u];
            cube[U][idx_u] = cube[F][idx_u];
            cube[F][idx_u] = cube[D][idx_u];
            cube[D][idx_u] = cube[B][idx_b];
            cube[B][idx_b] = temp[i];
        }
        rotateCounterClockwise(L);
    }
}

void Cube::upRotate(bool isReverse) {
    char temp[3];

    if (!isReverse) {
        for (int i = 0; i < 3; i++) {
            temp[i] = cube[F][i];

            cube[F][i] = cube[R][i];
            cube[R][i] = cube[B][i];
            cube[B][i] = cube[L][i];
            cube[L][i] = temp[i];
        }

        rotateClockwise(U);
    }
    else {
        for (int i = 0; i < 3; i++) {
            temp[i] = cube[F][i];

            cube[F][i] = cube[L][i];
            cube[L][i] = cube[B][i];
            cube[B][i] = cube[R][i];
            cube[R][i] = temp[i];
        }

        rotateCounterClockwise(U);
    }
}

void Cube::downRotate(bool isReverse) {
    char temp[3];

    if (!isReverse) {
        for (int i = 0; i < 3; i++) {
            temp[i] = cube[F][6 + i];

            cube[F][6 + i] = cube[L][6 + i];
            cube[L][6 + i] = cube[B][6 + i];
            cube[B][6 + i] = cube[R][6 + i];
            cube[R][6 + i] = temp[i];
        }

        rotateClockwise(D);
    }
    else {
        for (int i = 0; i < 3; i++) {
            temp[i] = cube[F][6 + i];

            cube[F][6 + i] = cube[R][6 + i];
            cube[R][6 + i] = cube[B][6 + i];
            cube[B][6 + i] = cube[L][6 + i];
            cube[L][6 + i] = temp[i];
        }

        rotateCounterClockwise(D);
    }
}

void Cube::frontRotate(bool isReverse) {
    if (!isReverse) {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            temp[i] = cube[U][6 + i];
            cube[U][6 + i] = cube[L][8 - 3 * i];
            cube[L][8 - 3 * i] = cube[D][2 - i];
            cube[D][2 - i] = cube[R][3 * i];
            cube[R][3 * i] = temp[i];
        }
        rotateClockwise(F);
    } else {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            temp[i] = cube[U][6 + i];
            cube[U][6 + i] = cube[R][3 * i];
            cube[R][3 * i] = cube[D][2 - i];
            cube[D][2 - i] = cube[L][8 - 3 * i];
            cube[L][8 - 3 * i] = temp[i];
        }
        rotateCounterClockwise(F);
    }
}

void Cube::backRotate(bool isReverse) {
    if (!isReverse) {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            temp[i] = cube[U][i]; 
            cube[U][i] = cube[R][2 + 3 * i];
            cube[R][2 + 3 * i] = cube[D][8 - i];
            cube[D][8 - i] = cube[L][6 - 3 * i];
            cube[L][6 - 3 * i] = temp[i];
        }
        rotateClockwise(B);
    } else {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            temp[i] = cube[U][i];
            cube[U][i] = cube[L][6 - 3 * i];
            cube[L][6 - 3 * i] = cube[D][8 - i];
            cube[D][8 - i] = cube[R][2 + 3 * i];
            cube[R][2 + 3 * i] = temp[i];
        }
        rotateCounterClockwise(B);
    }
}

bool Cube::isValidColor(char color) const {
    return color == 'W' || color == 'Y' || color == 'G' ||
           color == 'B' || color == 'O' || color == 'R';
}

void Cube::inputCube() {
    string faceName[6] = {"UP", "DOWN", "FRONT", "BACK", "LEFT", "RIGHT"};
    string input;

    cout << "\n===== ENTER CUBE COLORS =====\n";
    cout << "Use: W = White, Y = Yellow, G = Green, B = Blue, O = Orange, R = Red\n";

    for (int face = 0; face < 6; face++) {
        while (true) {
            cout << "\nEnter 9 colors for " << faceName[face] << " face: ";
            cin >> input;

            if (input.length() != 9) {
                cout << "Please enter exactly 9 colors!\n";
                continue;
            }

            bool valid = true;
            for (int i = 0; i < 9; i++) {
                input[i] = toupper(input[i]);
                if (!isValidColor(input[i])) {
                    valid = false;
                    break;
                }
            }

            if (!valid) {
                cout << "Invalid color! Use only W, Y, G, B, O, R.\n";
                continue;
            }

            for (int i = 0; i < 9; i++) {
                cube[face][i] = input[i];
            }
            break;
        }
    }
    cout << "\nCube input completed successfully!\n";
}

void Cube::applyMove(const string& move) {
    if (move == "R") rightRotate(false);
    else if (move == "R'") rightRotate(true);
    else if (move == "R2") { rightRotate(false); rightRotate(false); }
    else if (move == "L") leftRotate(false);
    else if (move == "L'") leftRotate(true);
    else if (move == "L2") { leftRotate(false); leftRotate(false); }
    else if (move == "U") upRotate(false);
    else if (move == "U'") upRotate(true);
    else if (move == "U2") { upRotate(false); upRotate(false); }
    else if (move == "D") downRotate(false);
    else if (move == "D'") downRotate(true);
    else if (move == "D2") { downRotate(false); downRotate(false); }
    else if (move == "F") frontRotate(false);
    else if (move == "F'") frontRotate(true);
    else if (move == "F2") { frontRotate(false); frontRotate(false); }
    else if (move == "B") backRotate(false);
    else if (move == "B'") backRotate(true);
    else if (move == "B2") { backRotate(false); backRotate(false); }
    else cout << "Invalid move: " << move << endl;
}

void Cube::applyMoveSequence(const string& seq) {
    stringstream ss(seq);
    string move;
    while (ss >> move) {
        applyMove(move);
    }
}

char Cube::getColor(Face f, int pos) const {
    return cube[f][pos];
}

bool Cube::isCrossEdgeSolved(Face sideFace) const {
    int dIdx = -1, sIdx = 7;
    char targetSideColor = ' ';

    if (sideFace == F) { dIdx = 1; targetSideColor = cube[F][4]; }
    else if (sideFace == R) { dIdx = 5; targetSideColor = cube[R][4]; }
    else if (sideFace == B) { dIdx = 7; targetSideColor = cube[B][4]; }
    else if (sideFace == L) { dIdx = 3; targetSideColor = cube[L][4]; }

    return (cube[D][dIdx] == 'W' && cube[sideFace][sIdx] == targetSideColor);
}

EdgeLocation Cube::findEdge(const Edge edges[12], char color1, char color2) const {
    for (int i = 0; i < 12; i++) {
        char c1 = getColor(edges[i].face1, edges[i].pos1);
        char c2 = getColor(edges[i].face2, edges[i].pos2);

        if (c1 == color1 && c2 == color2) return {i, true};
        if (c1 == color2 && c2 == color1) return {i, false};
    }
    return {-1, false};
}

string Cube::getStateString() const {
    std::string state = "";
    for (int f = 0; f < 6; f++) {
        for (int i = 0; i < 9; i++) {
            state += cube[f][i];
        }
    }
    return state;
}

bool Cube::isDownCornerSolved(int dCornerIdx) const{
    if(dCornerIdx < 4 || dCornerIdx > 7){
        return false;
    }
    const Corner& corner = DEFAULT_CORNERS[dCornerIdx];
    return getColor(corner.face1,corner.pos1)==getColor(corner.face1,4) && 
           getColor(corner.face2,corner.pos2)==getColor(corner.face2,4) && 
           getColor(corner.face3,corner.pos3)==getColor(corner.face3,4);
}

CornerLocation Cube::findCorner(const Corner corners[8], char c1, char c2, char c3) const {
    for (int i = 0; i < 8; i++) {
        const Corner& corner = corners[i];
        char color1 = getColor(corner.face1, corner.pos1);
        char color2 = getColor(corner.face2, corner.pos2);
        char color3 = getColor(corner.face3, corner.pos3);

        bool has1 = (color1 == c1 || color2 == c1 || color3 == c1);
        bool has2 = (color1 == c2 || color2 == c2 || color3 == c2);
        bool has3 = (color1 == c3 || color2 == c3 || color3 == c3);

        if (has1 && has2 && has3) {
            int whiteFacePos = -1;
            if (color1 == 'W') whiteFacePos = 0;
            else if (color2 == 'W') whiteFacePos = 1;
            else if (color3 == 'W') whiteFacePos = 2;
            return {i, whiteFacePos};
        }
    }
    return {-1, -1};
}

void Cube::debugCorners() const {
    std::cout << "\n===== CORNER DEBUG =====\n";

    for (int i = 0; i < 8; i++) {
        const Corner& c = DEFAULT_CORNERS[i];

        std::cout << i << ": "
             << getColor(c.face1, c.pos1)
             << getColor(c.face2, c.pos2)
             << getColor(c.face3, c.pos3)
             << endl;
    }
}

bool Cube::setStateString(const std::string& state) {
    if (state.size() != 54) return false;
    for (int i = 0; i < 54; i++) {
        char c = static_cast<char>(std::toupper(static_cast<unsigned char>(state[i])));
        if (!isValidColor(c)) return false;
        cube[i / 9][i % 9] = c;
    }
    return true;
}
