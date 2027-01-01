#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <emscripten/emscripten.h>

#include "Cube.h"
#include "CrossSolver.h"
#include "CornerSolver.h"
#include "MiddleLayerSolver.h"
#include "TopCrossSolver.h"
#include "TopCornerSolver.h"

namespace {
    Cube g_cube;

    std::string g_move_buffer;
    std::string g_state_buffer;
    std::string g_plan_json_buffer;

    struct StageMoveEntry {
        std::string move;
        std::string stage;
    };

    std::vector<std::string> splitTokens(const std::string& seq) {
        std::istringstream iss(seq);
        std::vector<std::string> out;
        std::string tok;
        while (iss >> tok) {
            out.push_back(tok);
        }
        return out;
    }

    std::string jsonEscape(const std::string& s) {
        std::string out;
        for (char c : s) {
            if (c == '"') out += "\\\"";
            else if (c == '\\') out += "\\\\";
            else out += c;
        }
        return out;
    }

    void appendMoves(std::vector<StageMoveEntry>& list, const std::string& seq, const std::string& stage) {
        for (const auto& m : splitTokens(seq)) {
            list.push_back({m, stage});
        }
    }
}

bool hasValidColorCounts(const std::string& s) {
    if (s.size() != 54) return false;
    int counts[256] = {0};
    for (unsigned char c : s) counts[c]++;
    return counts['W'] == 9 && counts['Y'] == 9 && counts['G'] == 9 &&
           counts['B'] == 9 && counts['O'] == 9 && counts['R'] == 9;
}

std::string buildSolvePlanJson(Cube& workCube) {
    std::vector<StageMoveEntry> plan;

    CrossSolver crossSolver(workCube);
    crossSolver.solveCross();
    appendMoves(plan, crossSolver.getMovesString(), "White Cross");

    CornerSolver cornerSolver(workCube);
    cornerSolver.solveDownCorners();
    appendMoves(plan, cornerSolver.getMovesString(), "First Layer");

    MiddleLayerSolver midSolver(workCube);
    midSolver.solveMiddleLayer();
    appendMoves(plan, midSolver.getMovesString(), "Middle Layer");

    TopCrossSolver topCrossSolver(workCube);
    topCrossSolver.solveTopCross();
    appendMoves(plan, topCrossSolver.getMovesString(), "Last Layer");

    TopCornerSolver topCornerSolver(workCube);
    topCornerSolver.solveTopCorners();
    appendMoves(plan, topCornerSolver.getMovesString(), "Last Layer");

    std::ostringstream oss;
    oss << "{\"totalMoves\":" << plan.size()
        << ",\"finalState\":\"" << jsonEscape(workCube.getStateString()) << "\""
        << ",\"steps\":[";

    for (size_t i = 0; i < plan.size(); ++i) {
        if (i > 0) oss << ",";
        oss << "{\"index\":" << i
            << ",\"move\":\"" << jsonEscape(plan[i].move) << "\""
            << ",\"stage\":\"" << jsonEscape(plan[i].stage) << "\"}";
    }

    oss << "]}";
    return oss.str();
}

extern "C" {

    EMSCRIPTEN_KEEPALIVE
    void reset_cube() {
        g_cube = Cube();
        g_move_buffer.clear();
        std::cout << "\nAFTER RESET:\n";
        g_cube.debugCorners();
    }

    EMSCRIPTEN_KEEPALIVE
    void apply_move_seq(const char* seq) {
        if (seq != nullptr) {
            g_cube.applyMoveSequence(std::string(seq));
        }
        std::cout << "\nAFTER MOVE SEQUENCE:\n";
        g_cube.debugCorners();
    }

    EMSCRIPTEN_KEEPALIVE
    const char* run_cross_solver() {
        std::cout << "\nBEFORE CROSS:\n";
        g_cube.debugCorners();

        CrossSolver solver(g_cube);
        solver.solveCross();

        std::cout << "\nAFTER CROSS:\n";
        g_cube.debugCorners();

        g_move_buffer = solver.getMovesString();
        return g_move_buffer.c_str();
    }

    EMSCRIPTEN_KEEPALIVE
    const char* run_corner_solver() {
        CornerSolver solver(g_cube);
        solver.solveDownCorners();
        g_move_buffer = solver.getMovesString();
        return g_move_buffer.c_str();
    }

    EMSCRIPTEN_KEEPALIVE
    const char* run_middle_layer_solver() {
        MiddleLayerSolver solver(g_cube);
        solver.solveMiddleLayer();
        g_move_buffer = solver.getMovesString();
        return g_move_buffer.c_str();
    }

    EMSCRIPTEN_KEEPALIVE
    const char* run_top_cross_solver() {
        TopCrossSolver solver(g_cube);
        solver.solveTopCross();
        g_move_buffer = solver.getMovesString();
        return g_move_buffer.c_str();
    }

    EMSCRIPTEN_KEEPALIVE
    const char* run_top_corners_solver() {
        TopCornerSolver solver(g_cube);
        solver.solveTopCorners();
        g_move_buffer = solver.getMovesString();
        return g_move_buffer.c_str();
    }

    EMSCRIPTEN_KEEPALIVE
    const char* get_cube_state() {
        g_state_buffer = g_cube.getStateString();
        return g_state_buffer.c_str();
    }

    // Generates the complete stage-tagged solution sequence on a fresh cube scrambled with `scramble`
    EMSCRIPTEN_KEEPALIVE
    const char* solve_full_cube_json(const char* scramblePtr) {
        std::string scramble = (scramblePtr != nullptr) ? scramblePtr : "";

        Cube workCube;
        if (!scramble.empty()) {
            workCube.applyMoveSequence(scramble);
        }

        std::vector<StageMoveEntry> plan;

        CrossSolver crossSolver(workCube);
        crossSolver.solveCross();
        appendMoves(plan, crossSolver.getMovesString(), "White Cross");

        CornerSolver cornerSolver(workCube);
        cornerSolver.solveDownCorners();
        appendMoves(plan, cornerSolver.getMovesString(), "First Layer");

        MiddleLayerSolver midSolver(workCube);
        midSolver.solveMiddleLayer();
        appendMoves(plan, midSolver.getMovesString(), "Middle Layer");

        TopCrossSolver topCrossSolver(workCube);
        topCrossSolver.solveTopCross();
        appendMoves(plan, topCrossSolver.getMovesString(), "Last Layer");

        TopCornerSolver topCornerSolver(workCube);
        topCornerSolver.solveTopCorners();
        appendMoves(plan, topCornerSolver.getMovesString(), "Last Layer");

        std::ostringstream oss;
        oss << "{\"totalMoves\":" << plan.size()
            << ",\"finalState\":\"" << jsonEscape(workCube.getStateString()) << "\""
            << ",\"steps\":[";

        for (size_t i = 0; i < plan.size(); ++i) {
            if (i > 0) oss << ",";
            oss << "{\"index\":" << i
                << ",\"move\":\"" << jsonEscape(plan[i].move) << "\""
                << ",\"stage\":\"" << jsonEscape(plan[i].stage) << "\"}";
        }

        oss << "]}";
        g_plan_json_buffer = buildSolvePlanJson(workCube);
        return g_plan_json_buffer.c_str();
    }

    EMSCRIPTEN_KEEPALIVE
    bool set_cube_state(const char* statePtr) {
        if (statePtr == nullptr) return false;
        std::string state(statePtr);
        if (!hasValidColorCounts(state)) return false;
        return g_cube.setStateString(state);
    }

    EMSCRIPTEN_KEEPALIVE
    const char* solve_state_json(const char* statePtr) {
        if (statePtr == nullptr) {
            g_plan_json_buffer = "{\"totalMoves\":0,\"steps\":[]}";
            return g_plan_json_buffer.c_str();
        }

        std::string state(statePtr);
        Cube workCube;
        if (!hasValidColorCounts(state) || !workCube.setStateString(state)) {
            g_plan_json_buffer = "{\"totalMoves\":0,\"steps\":[]}";
            return g_plan_json_buffer.c_str();
        }

        g_plan_json_buffer = buildSolvePlanJson(workCube);
        return g_plan_json_buffer.c_str();
    }    
}
