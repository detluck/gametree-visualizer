#pragma once

#include <cstdint>
#include <vector>

namespace gtv::game {

enum class Player : int { None = 0, Black = 1, White = -1 };

class OthelloState {
public:
    OthelloState();
    OthelloState(uint64_t black, uint64_t white, Player currentPlayer);

    void reset();

    // move logic
    uint64_t getValidMovesMask() const;
    std::vector<int> getValidMoves() const;
    bool isValidMove(int index) const;
    bool makeMove(int index);

    // game status
    bool isGameOver() const;
    bool hasValidMoves() const;
    Player getWinner() const;
    int getBlackCount() const;
    int getWhiteCount() const;
    int evaluate(Player perspective) const;

    // getters
    Player currentPlayer() const;
    uint64_t blackBoard() const;
    uint64_t whiteBoard() const;
    Player cellAt(int index) const;

    bool operator==(const OthelloState& other) const = default;

private:
    uint64_t m_black = 0ULL;
    uint64_t m_white = 0ULL;
    Player m_currentPlayer = Player::Black;
};
} // namespace gtv::game
