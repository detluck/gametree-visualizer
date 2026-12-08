#pragma once

#include "cpp/algorithms/igametreealgorithm.h"

#include <vector>

namespace gtv::algo {

class MinimaxAlgorithm final : public IGameTreeAlgorithm {
public:
    explicit MinimaxAlgorithm(int maxDepth = 3, bool useAlphaBeta = true);

    void setMaxDepth(int maxDepth);
    void setUseAlphaBeta(bool useAlphaBeta);

    void startSearch(const gtv::game::OthelloState& rootState) override;
    bool step() override;

    [[nodiscard]] const std::vector<GameTreeNode>& nodes() const override;
    [[nodiscard]] int bestMove() const override;
    [[nodiscard]] virtual QString name() const override;

private:
    struct StackFrame {
        int nodeId{-1};
        std::vector<int> candidateMoves{};
        std::size_t nextMoveIndex{0};
        bool initialized{false};
        bool isMaximizing{true};
        double bestValue{0.0};
        int bestChildNodeId{-1};
    };

    void markBestPath();
    void clearActiveFlags();

    int m_maxDepth{3};
    bool m_useAlphaBeta{true};
    gtv::game::Player m_maximizingPlayer{gtv::game::Player::White};

    std::vector<GameTreeNode> m_nodes{};
    std::vector<StackFrame> m_stack{};
    std::vector<int> m_bestChildForNode{};
    int m_bestMove{-1};
};

} // namespace gtv::algo
