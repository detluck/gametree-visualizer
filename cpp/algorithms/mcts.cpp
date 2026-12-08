#include "cpp/algorithms/mcts.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

namespace gtv::algo {

namespace {

std::vector<int> legalMovesOrPass(const gtv::game::OthelloState& state) {
    if (state.isGameOver()) {
        return {};
    }
    std::vector<int> moves = state.getValidMoves();
    if (moves.empty()) {
        moves.push_back(-1); // Forced pass in Othello
    }
    return moves;
}

} // namespace

MctsAlgorithm::MctsAlgorithm(int maxIterations, double explorationConstant)
    : m_maxIterations{std::max(1, maxIterations)},
      m_explorationConstant{std::max(0.0, explorationConstant)}, m_rng{std::random_device{}()} {}

void MctsAlgorithm::setMaxIterations(int maxIterations) {
    m_maxIterations = std::max(1, maxIterations);
}

void MctsAlgorithm::setExplorationConstant(double explorationConstant) {
    m_explorationConstant = std::max(0.0, explorationConstant);
}

void MctsAlgorithm::startSearch(const gtv::game::OthelloState& rootState) {
    m_nodes.clear();
    m_meta.clear();
    m_completedIterations = 0;
    m_bestMove = -1;
    m_rootPlayer = rootState.currentPlayer();

    GameTreeNode root;
    root.id = 0;
    root.parentId = -1;
    root.move = -1;
    root.depth = 0;
    root.state = rootState;
    root.isActive = true;

    MctsMeta rootMeta;
    rootMeta.untriedMoves = legalMovesOrPass(rootState);

    m_nodes.push_back(root);
    m_meta.push_back(std::move(rootMeta));
}

bool MctsAlgorithm::step() {
    clearActiveFlags();

    if (m_nodes.empty() || m_completedIterations >= m_maxIterations) {
        return false;
    }

    int currentId = 0;
    m_nodes[0].isActive = true;

    // 1. Selection: descend via UCB1 while current node is fully expanded and non-terminal
    while (m_meta[static_cast<std::size_t>(currentId)].untriedMoves.empty() &&
           !m_meta[static_cast<std::size_t>(currentId)].children.empty()) {
        currentId = selectBestUcb1Child(currentId);
        m_nodes[static_cast<std::size_t>(currentId)].isActive = true;
    }

    // 2. Expansion: pop one untried move and append a new child node
    auto& currentMeta = m_meta[static_cast<std::size_t>(currentId)];
    if (!currentMeta.untriedMoves.empty()) {
        std::uniform_int_distribution<std::size_t> dist(0, currentMeta.untriedMoves.size() - 1);
        const std::size_t pickIdx = dist(m_rng);
        const int move = currentMeta.untriedMoves[pickIdx];
        currentMeta.untriedMoves[pickIdx] = currentMeta.untriedMoves.back();
        currentMeta.untriedMoves.pop_back();

        gtv::game::OthelloState childState = m_nodes[static_cast<std::size_t>(currentId)].state;
        [[maybe_unused]] const bool ok = childState.makeMove(move);

        const int childId = static_cast<int>(m_nodes.size());
        GameTreeNode child;
        child.id = childId;
        child.parentId = currentId;
        child.move = move;
        child.depth = m_nodes[static_cast<std::size_t>(currentId)].depth + 1;
        child.state = childState;
        child.isActive = true;

        MctsMeta childMeta;
        childMeta.untriedMoves = legalMovesOrPass(childState);

        currentMeta.children.push_back(childId);
        m_nodes.push_back(child);
        m_meta.push_back(std::move(childMeta));

        currentId = childId;
    }

    // 3. Simulation: random playout from `currentId` until terminal state
    const double reward = simulatePlayout(m_nodes[static_cast<std::size_t>(currentId)].state);

    // 4. backpropagation: update visit counts and win totals up to root
    backpropagate(currentId, reward);
    ++m_completedIterations;

    updateUcb1Scores();
    markBestPath();

    // Update bestMove after every iteration (robust child = most visited root child)
    int mostVisits = -1;
    for (const int childId : m_meta[0].children) {
        const auto& childNode = m_nodes[static_cast<std::size_t>(childId)];
        if (childNode.visits > mostVisits) {
            mostVisits = childNode.visits;
            m_bestMove = childNode.move;
        }
    }

    return m_completedIterations < m_maxIterations;
}

const std::vector<GameTreeNode>& MctsAlgorithm::nodes() const {
    return m_nodes;
}

int MctsAlgorithm::bestMove() const {
    return m_bestMove;
}

QString MctsAlgorithm::name() const {
    return QStringLiteral("MCTS");
}

int MctsAlgorithm::selectBestUcb1Child(int nodeId) const {
    const auto& parentNode = m_nodes[static_cast<std::size_t>(nodeId)];
    const auto& children = m_meta[static_cast<std::size_t>(nodeId)].children;
    const double logParentVisits = std::log(static_cast<double>(std::max(1, parentNode.visits)));

    // Perspective flip: if it's the opponent's turn at `nodeId`, they minimize `m_rootPlayer`'s win
    // rate
    const bool isRootPlayerTurn = (parentNode.state.currentPlayer() == m_rootPlayer);

    int bestChildId = children.front();
    double bestScore = -std::numeric_limits<double>::infinity();

    for (const int childId : children) {
        const auto& child = m_nodes[static_cast<std::size_t>(childId)];
        if (child.visits == 0) {
            return childId;
        }

        const double winRate = child.value / static_cast<double>(child.visits);
        const double exploitation = isRootPlayerTurn ? winRate : (1.0 - winRate);
        const double exploration =
            m_explorationConstant * std::sqrt(logParentVisits / static_cast<double>(child.visits));
        const double ucb1 = exploitation + exploration;

        if (ucb1 > bestScore) {
            bestScore = ucb1;
            bestChildId = childId;
        }
    }

    return bestChildId;
}

double MctsAlgorithm::simulatePlayout(gtv::game::OthelloState state) {
    while (!state.isGameOver()) {
        const std::vector<int> moves = state.getValidMoves();
        if (moves.empty()) {
            [[maybe_unused]] const bool passed = state.makeMove(-1);
        } else {
            std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
            [[maybe_unused]] const bool moved = state.makeMove(moves[dist(m_rng)]);
        }
    }

    const gtv::game::Player winner = state.getWinner();
    if (winner == m_rootPlayer) {
        return 1.0;
    }
    if (winner == gtv::game::Player::None) {
        return 0.5;
    }
    return 0.0;
}

void MctsAlgorithm::backpropagate(int nodeId, double reward) {
    int current = nodeId;
    while (current >= 0) {
        auto& node = m_nodes[static_cast<std::size_t>(current)];
        node.visits += 1;
        node.value += reward;
        current = node.parentId;
    }
}

void MctsAlgorithm::updateUcb1Scores() {
    for (auto& node : m_nodes) {
        if (node.parentId < 0 || node.visits == 0) {
            node.ucb1Score = 0.0;
            continue;
        }

        const auto& parent = m_nodes[static_cast<std::size_t>(node.parentId)];
        const bool isRootPlayerTurn = (parent.state.currentPlayer() == m_rootPlayer);
        const double winRate = node.value / static_cast<double>(node.visits);
        const double exploitation = isRootPlayerTurn ? winRate : (1.0 - winRate);
        const double exploration =
            m_explorationConstant *
            std::sqrt(std::log(static_cast<double>(std::max(1, parent.visits))) /
                      static_cast<double>(node.visits));

        node.ucb1Score = exploitation + exploration;
    }
}

void MctsAlgorithm::markBestPath() {
    for (auto& node : m_nodes) {
        node.isBestPath = false;
    }

    int current = 0;
    while (current >= 0) {
        m_nodes[static_cast<std::size_t>(current)].isBestPath = true;

        int nextChild = -1;
        int bestVisits = -1;
        for (const int childId : m_meta[static_cast<std::size_t>(current)].children) {
            const int v = m_nodes[static_cast<std::size_t>(childId)].visits;
            if (v > bestVisits) {
                bestVisits = v;
                nextChild = childId;
            }
        }
        current = nextChild;
    }
}

void MctsAlgorithm::clearActiveFlags() {
    for (auto& node : m_nodes) {
        node.isActive = false;
    }
}

} // namespace gtv::algo
