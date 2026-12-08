#pragma once

#include "cpp/algorithms/gametreenode.h"
#include "cpp/game/othellostate.h"

#include <QString>

#include <vector>

namespace gtv::algo {

class IGameTreeAlgorithm {
public:
    virtual ~IGameTreeAlgorithm() = default;

    // non movable, non-copyable
    IGameTreeAlgorithm(const IGameTreeAlgorithm&) = delete;
    IGameTreeAlgorithm& operator=(const IGameTreeAlgorithm&) = delete;
    IGameTreeAlgorithm(IGameTreeAlgorithm&&) = delete;
    IGameTreeAlgorithm& operator=(IGameTreeAlgorithm&&) = delete;

    // Initializes internal tree state and creates the root node from `rootState`
    virtual void startSearch(const gtv::game::OthelloState& rootState) = 0;

    // Advances the search by one visualizable increment (one node expansion or MCTS rollout).
    // Returns true while work remains, false once finished.
    virtual bool step() = 0;

    // Exposes the current explored tree snapshot for GameTreeModel
    [[nodiscard]] virtual const std::vector<GameTreeNode>& nodes() const = 0;

    // Returns the best board square index (0..63) found so far (-1 if none)
    [[nodiscard]] virtual int bestMove() const = 0;

    // Metadata for QML status/metrics overlays
    [[nodiscard]] virtual QString name() const = 0;
    [[nodiscard]] virtual int exploredNodeCount() const {
        return static_cast<int>(nodes().size());
    }

protected:
    IGameTreeAlgorithm() = default;
};

} // namespace gtv::algo
