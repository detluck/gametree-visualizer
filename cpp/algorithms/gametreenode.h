#pragma once

#include "cpp/game/othellostate.h"

#include <limits>

namespace gtv::algo {

struct GameTreeNode {
    int id{-1};
    int parentId{-1};
    int move{-1}; // board square index, -1 for root
    int depth{0};
    gtv::game::OthelloState state{};

    // metrics
    double value{0.0};     // Heuristic score (Minimax) or total reward (MCTS)
    int visits{0};         // MCTS visit count
    double ucb1Score{0.0}; // MCTS UCB1 priority score
    double alpha{-std::numeric_limits<double>::infinity()};
    double beta{std::numeric_limits<double>::infinity()};

    // Visualization States
    bool isPruned{false};   // Alpha-Beta cutoff
    bool isBestPath{false}; // Principal variation / chosen move
    bool isActive{false};   // Currently being evaluated

    // Normalized 2D Layout Coordinates for SearchTreeCanvas
    double x{0.5};
    double y{0.0};
};

} // namespace gtv::algo
