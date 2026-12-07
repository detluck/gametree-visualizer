#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

#include <cstdint>
#include <vector>

namespace gtv::game {

Q_NAMESPACE

enum class Player : int { None = 0, Black = 1, White = -1 };
Q_ENUM_NS(Player)

class OthelloState {
public:
    OthelloState();
    OthelloState(uint64_t black, uint64_t white, Player currentPlayer);

    void reset();

    // move logic
    [[nodiscard]] uint64_t getValidMovesMask() const;
    [[nodiscard]] std::vector<int> getValidMoves() const;
    [[nodiscard]] bool isValidMove(int index) const;
    [[nodiscard]] bool makeMove(int index);

    // game status
    [[nodiscard]] bool isGameOver() const;
    [[nodiscard]] bool hasValidMoves() const;
    [[nodiscard]] Player getWinner() const;
    [[nodiscard]] int getBlackCount() const;
    [[nodiscard]] int getWhiteCount() const;
    [[nodiscard]] int evaluate(Player perspective) const;

    // getters
    [[nodiscard]] Player currentPlayer() const;
    [[nodiscard]] uint64_t blackBoard() const;
    [[nodiscard]] uint64_t whiteBoard() const;
    [[nodiscard]] Player cellAt(int index) const;

    [[nodiscard]] static QString calculateCoordinate(int index);

    bool operator==(const OthelloState& other) const = default;

private:
    uint64_t m_black = 0ULL;
    uint64_t m_white = 0ULL;
    Player m_currentPlayer = Player::Black;
};
} // namespace gtv::game

namespace GameForeign {
Q_NAMESPACE
QML_FOREIGN_NAMESPACE(gtv::game)
QML_NAMED_ELEMENT(Game)
} // namespace GameForeign
