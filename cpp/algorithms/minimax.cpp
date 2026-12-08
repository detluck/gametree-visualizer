#include "cpp/algorithms/minimax.h"

#include <algorithm>

namespace gtv::algo {

namespace {
constexpr double INF = std::numeric_limits<double>::infinity();
} // namespace

MinimaxAlgorithm::MinimaxAlgorithm(int maxDepth, bool useAlphaBeta)
    : m_maxDepth{std::max(1, maxDepth)}, m_useAlphaBeta{useAlphaBeta} {}

void MinimaxAlgorithm::setMaxDepth(int maxDepth) {
    m_maxDepth = std::max(1, maxDepth);
}

void MinimaxAlgorithm::setUseAlphaBeta(bool useAlphaBeta) {
    m_useAlphaBeta = useAlphaBeta;
}

void MinimaxAlgorithm::startSearch(const gtv::game::OthelloState& rootState) {
    m_nodes.clear();
    m_stack.clear();
    m_bestChildForNode.clear();
    m_bestMove = -1;
    m_maximizingPlayer = rootState.currentPlayer();

    GameTreeNode root;
    root.id = 0;
    root.parentId = -1;
    root.move = -1;
    root.depth = 0;
    root.state = rootState;
    root.alpha = -INF;
    root.beta = INF;
    root.isActive = true;

    m_nodes.push_back(root);
    m_bestChildForNode.push_back(-1);

    StackFrame rootFrame;
    rootFrame.nodeId = 0;
    m_stack.push_back(std::move(rootFrame));
}

bool MinimaxAlgorithm::step() {
    clearActiveFlags();

    if (m_stack.empty()) {
        return false;
    }

    StackFrame& frame = m_stack.back();
    GameTreeNode& node = m_nodes[static_cast<std::size_t>(frame.nodeId)];
    node.isActive = true;

    // 1. First visit to this node: check terminal/depth cutoff or generate legal moves
    if (!frame.initialized) {
        frame.initialized = true;
        frame.isMaximizing = (node.state.currentPlayer() == m_maximizingPlayer);
        frame.bestValue = frame.isMaximizing ? -INF : INF;

        if (node.depth >= m_maxDepth || node.state.isGameOver()) {
            node.value = static_cast<double>(node.state.evaluate(m_maximizingPlayer));
            const double leafValue = node.value;
            const int childId = node.id;
            const int parentId = node.parentId;
            m_stack.pop_back();

            // Propagate leaf score into parent frame immediately
            if (!m_stack.empty() && parentId == m_stack.back().nodeId) {
                StackFrame& parentFrame = m_stack.back();
                GameTreeNode& parentNode = m_nodes[static_cast<std::size_t>(parentId)];
                if (parentFrame.isMaximizing) {
                    if (leafValue > parentFrame.bestValue) {
                        parentFrame.bestValue = leafValue;
                        parentFrame.bestChildNodeId = childId;
                    }
                    parentNode.alpha = std::max(parentNode.alpha, parentFrame.bestValue);
                } else {
                    if (leafValue < parentFrame.bestValue) {
                        parentFrame.bestValue = leafValue;
                        parentFrame.bestChildNodeId = childId;
                    }
                    parentNode.beta = std::min(parentNode.beta, parentFrame.bestValue);
                }
                parentNode.value = parentFrame.bestValue;
            }
            return !m_stack.empty();
        }

        frame.candidateMoves = node.state.getValidMoves();
        if (frame.candidateMoves.empty()) {
            // -1 represents a pass move
            frame.candidateMoves.push_back(-1);
        }
    }

    // 2. Check Alpha-Beta cutoff before expanding remaining siblings
    if (m_useAlphaBeta && frame.nextMoveIndex > 0 &&
        frame.nextMoveIndex < frame.candidateMoves.size() && node.alpha >= node.beta) {
        // Create placeholder nodes for skipped siblings so QML can render pruned branches
        for (; frame.nextMoveIndex < frame.candidateMoves.size(); ++frame.nextMoveIndex) {
            const int skippedMove = frame.candidateMoves[frame.nextMoveIndex];
            gtv::game::OthelloState prunedState = node.state;
            [[maybe_unused]] const bool ok = prunedState.makeMove(skippedMove);

            GameTreeNode prunedNode;
            prunedNode.id = static_cast<int>(m_nodes.size());
            prunedNode.parentId = node.id;
            prunedNode.move = skippedMove;
            prunedNode.depth = node.depth + 1;
            prunedNode.state = prunedState;
            prunedNode.alpha = node.alpha;
            prunedNode.beta = node.beta;
            prunedNode.isPruned = true;

            m_nodes.push_back(prunedNode);
            m_bestChildForNode.push_back(-1);
        }
        return true;
    }

    // 3. Expand next unvisited child move
    if (frame.nextMoveIndex < frame.candidateMoves.size()) {
        const int move = frame.candidateMoves[frame.nextMoveIndex++];
        gtv::game::OthelloState childState = node.state;
        [[maybe_unused]] const bool ok = childState.makeMove(move);

        const int childId = static_cast<int>(m_nodes.size());
        GameTreeNode child;
        child.id = childId;
        child.parentId = node.id;
        child.move = move;
        child.depth = node.depth + 1;
        child.state = childState;
        child.alpha = node.alpha;
        child.beta = node.beta;
        child.isActive = true;

        node.isActive = false;
        m_nodes.push_back(child);
        m_bestChildForNode.push_back(-1);

        StackFrame childFrame;
        childFrame.nodeId = childId;
        m_stack.push_back(std::move(childFrame));
        return true;
    }

    // 4. All children finished: finalize this node and propagate upward
    node.value = frame.bestValue;
    m_bestChildForNode[static_cast<std::size_t>(node.id)] = frame.bestChildNodeId;

    const double resolvedValue = node.value;
    const int resolvedNodeId = node.id;
    const int parentId = node.parentId;
    m_stack.pop_back();

    if (!m_stack.empty() && parentId == m_stack.back().nodeId) {
        StackFrame& parentFrame = m_stack.back();
        GameTreeNode& parentNode = m_nodes[static_cast<std::size_t>(parentId)];
        if (parentFrame.isMaximizing) {
            if (resolvedValue > parentFrame.bestValue) {
                parentFrame.bestValue = resolvedValue;
                parentFrame.bestChildNodeId = resolvedNodeId;
            }
            parentNode.alpha = std::max(parentNode.alpha, parentFrame.bestValue);
        } else {
            if (resolvedValue < parentFrame.bestValue) {
                parentFrame.bestValue = resolvedValue;
                parentFrame.bestChildNodeId = resolvedNodeId;
            }
            parentNode.beta = std::min(parentNode.beta, parentFrame.bestValue);
        }
        parentNode.value = parentFrame.bestValue;
        parentNode.isActive = true;
    } else {
        // trace principal variation and record bestMove
        clearActiveFlags();
        markBestPath();
        const int bestRootChild = m_bestChildForNode[0];
        if (bestRootChild >= 0 && static_cast<std::size_t>(bestRootChild) < m_nodes.size()) {
            m_bestMove = m_nodes[static_cast<std::size_t>(bestRootChild)].move;
        }
    }

    return !m_stack.empty();
}

const std::vector<GameTreeNode>& MinimaxAlgorithm::nodes() const {
    return m_nodes;
}

int MinimaxAlgorithm::bestMove() const {
    return m_bestMove;
}

void MinimaxAlgorithm::markBestPath() {
    int current = 0;
    while (current >= 0 && static_cast<std::size_t>(current) < m_nodes.size()) {
        m_nodes[static_cast<std::size_t>(current)].isBestPath = true;
        current = m_bestChildForNode[static_cast<std::size_t>(current)];
    }
}

void MinimaxAlgorithm::clearActiveFlags() {
    for (auto& node : m_nodes) {
        node.isActive = false;
    }
}

QString MinimaxAlgorithm::name() const {
    return m_useAlphaBeta ? QStringLiteral("Alpha-Beta") : QStringLiteral("Minimax");
}

} // namespace gtv::algo
