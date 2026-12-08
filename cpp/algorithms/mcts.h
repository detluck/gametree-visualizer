#pragma once

#include "cpp/algorithms/igametreealgorithm.h"

#include <QString>

#include <random>
#include <vector>

namespace gtv::algo {

class MctsAlgorithm final : public IGameTreeAlgorithm {
public:
    explicit MctsAlgorithm(int maxIterations = 200, double explorationConstant = 1.41421356237);

    void setMaxIterations(int maxIterations);
    void setExplorationConstant(double explorationConstant);

    void startSearch(const gtv::game::OthelloState& rootState) override;
    bool step() override;

    [[nodiscard]] const std::vector<GameTreeNode>& nodes() const override;
    [[nodiscard]] int bestMove() const override;
    [[nodiscard]] QString name() const override;

private:
    struct MctsMeta {
        std::vector<int> children{};
        std::vector<int> untriedMoves{};
    };

    [[nodiscard]] int selectBestUcb1Child(int nodeId) const;
    [[nodiscard]] double simulatePlayout(gtv::game::OthelloState state);
    void backpropagate(int nodeId, double reward);
    void updateUcb1Scores();
    void markBestPath();
    void clearActiveFlags();

    int m_maxIterations{200};
    double m_explorationConstant{1.41421356237};
    int m_completedIterations{0};
    gtv::game::Player m_rootPlayer{gtv::game::Player::White};

    std::vector<GameTreeNode> m_nodes{};
    std::vector<MctsMeta> m_meta{};
    std::mt19937 m_rng{};
    int m_bestMove{-1};
};

} // namespace gtv::algo
