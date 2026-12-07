#include "othellostate.h"

#include <bit>
#include <cstdint>

using namespace Qt::StringLiterals;

namespace gtv::game {

namespace {

constexpr int BOARD_SIZE = 64;

constexpr uint64_t NOT_A_FILE = 0xfefefefefefefefeULL; // masks column A
constexpr uint64_t NOT_H_FILE = 0x7f7f7f7f7f7f7f7fULL; // masks column H
// corners (A1, H1, A8, H8) — permanent anchors that can never be flipped
constexpr uint64_t MASK_100 = 0x8100000000000081ULL;
// X-squares (B2, G2, B7, G7) — diagonal to corners
constexpr uint64_t MASK_M40 = 0x0042000000004200ULL;
// C-squares (B1, G1, A2, H2, A7, H7, B8, G8)
constexpr uint64_t MASK_M20 = 0x4281000000008142ULL;
// A-squares (C1, F1, A3, H3, A6, H6, C8, F8)
constexpr uint64_t MASK_10 = 0x2400810000810024ULL;
// Inner danger ring (C2-F2, B3-B6, G3-G6, C7-F7)
constexpr uint64_t MASK_M5 = 0x0024420000422400ULL;
// B-squares (D1, E1, A4, H4, A5, H5, D8, E8)
constexpr uint64_t MASK_5 = 0x1800008181000018ULL;
// remaining 16 inner squares have weight 1:
constexpr uint64_t MASK_1 = 0x00003c3c3c3c0000ULL;

// computes the total positional weight of a player bitboard in O(1) time
// instead of looping through all 64 squares, we intersect the bitboard with each
// precomputed positional mask and count set bits via hardware instructions
constexpr int evalBoardMasks(uint64_t bb) noexcept {
    return 100 * std::popcount(bb & MASK_100) - 40 * std::popcount(bb & MASK_M40) -
           20 * std::popcount(bb & MASK_M20) + 10 * std::popcount(bb & MASK_10) -
           5 * std::popcount(bb & MASK_M5) + 5 * std::popcount(bb & MASK_5) +
           1 * std::popcount(bb & MASK_1);
}

enum class Dir { N, S, E, W, NE, NW, SE, SW };

template <Dir D>
constexpr uint64_t shift(uint64_t bb) noexcept {
    if constexpr (D == Dir::N)
        return bb >> 8;
    if constexpr (D == Dir::S)
        return bb << 8;
    if constexpr (D == Dir::E)
        return (bb << 1) & NOT_A_FILE;
    if constexpr (D == Dir::W)
        return (bb >> 1) & NOT_H_FILE;
    if constexpr (D == Dir::NE)
        return (bb >> 7) & NOT_A_FILE;
    if constexpr (D == Dir::NW)
        return (bb >> 9) & NOT_H_FILE;
    if constexpr (D == Dir::SE)
        return (bb << 9) & NOT_A_FILE;
    if constexpr (D == Dir::SW)
        return (bb << 7) & NOT_H_FILE;
}

template <Dir D>
constexpr uint64_t rayMoves(uint64_t own, uint64_t opp) noexcept {
    // up to 6 opponent discs can be bracketed on an 8x8 board
    uint64_t candidates = opp & shift<D>(own);
    candidates |= opp & shift<D>(candidates);
    candidates |= opp & shift<D>(candidates);
    candidates |= opp & shift<D>(candidates);
    candidates |= opp & shift<D>(candidates);
    candidates |= opp & shift<D>(candidates);
    return shift<D>(candidates);
}

template <Dir D>
constexpr uint64_t rayFlips(uint64_t moveBit, uint64_t own, uint64_t opp) noexcept {
    uint64_t line = shift<D>(moveBit) & opp;
    line |= shift<D>(line) & opp;
    line |= shift<D>(line) & opp;
    line |= shift<D>(line) & opp;
    line |= shift<D>(line) & opp;
    line |= shift<D>(line) & opp;
    return (shift<D>(line) & own) ? line : 0ULL;
}

constexpr uint64_t computeValidMoves(uint64_t own, uint64_t opp) noexcept {
    const uint64_t empty = ~(own | opp);
    return (rayMoves<Dir::N>(own, opp) | rayMoves<Dir::S>(own, opp) | rayMoves<Dir::E>(own, opp) |
            rayMoves<Dir::W>(own, opp) | rayMoves<Dir::NE>(own, opp) | rayMoves<Dir::NW>(own, opp) |
            rayMoves<Dir::SE>(own, opp) | rayMoves<Dir::SW>(own, opp)) &
           empty;
}

constexpr uint64_t computeFlips(int index, uint64_t own, uint64_t opp) noexcept {
    if (index < 0 || index >= 64)
        return 0ULL;
    const uint64_t moveBit = 1ULL << index;
    if ((own | opp) & moveBit) {
        return 0ULL;
    }

    return rayFlips<Dir::N>(moveBit, own, opp) | rayFlips<Dir::S>(moveBit, own, opp) |
           rayFlips<Dir::E>(moveBit, own, opp) | rayFlips<Dir::W>(moveBit, own, opp) |
           rayFlips<Dir::NE>(moveBit, own, opp) | rayFlips<Dir::NW>(moveBit, own, opp) |
           rayFlips<Dir::SE>(moveBit, own, opp) | rayFlips<Dir::SW>(moveBit, own, opp);
}
} // namespace

OthelloState::OthelloState() {
    reset();
}

OthelloState::OthelloState(uint64_t black, uint64_t white, Player currentPlayer)
    : m_black(black), m_white(white), m_currentPlayer(currentPlayer) {}

void OthelloState::reset() {
    // othello start positions (D4=27, E4=28, D5=35, E5=36)
    m_white = (1ULL << 27) | (1ULL << 36);
    m_black = (1ULL << 28) | (1ULL << 35);
    m_currentPlayer = Player::Black;
}

uint64_t OthelloState::getValidMovesMask() const {
    if (m_currentPlayer == Player::Black) {
        return computeValidMoves(m_black, m_white);
    }
    if (m_currentPlayer == Player::White) {
        return computeValidMoves(m_white, m_black);
    }
    return 0ULL;
}

std::vector<int> OthelloState::getValidMoves() const {
    uint64_t mask = getValidMovesMask();
    std::vector<int> moves;
    moves.reserve(std::popcount(mask));

    while (mask != 0ULL) {
        moves.push_back(
            std::countr_zero(mask)); // count the index of lowest setted bit(first valid move)
        mask &= (mask - 1);          // clear the lowest setted bit
    }
    return moves;
}

bool OthelloState::isValidMove(int index) const {
    if (index < 0 || index >= 64)
        return false;
    return (getValidMovesMask() & (1ULL << index)) != 0ULL;
}

bool OthelloState::makeMove(int index) {
    if (m_currentPlayer == Player::None)
        return false;
    const Player opponent = (m_currentPlayer == Player::Black) ? Player::White : Player::Black;

    if (index == -1) {
        if (hasValidMoves())
            return false;
        m_currentPlayer = opponent;
        return true;
    }

    uint64_t& own = (m_currentPlayer == Player::Black) ? m_black : m_white;
    uint64_t& opp = (m_currentPlayer == Player::Black) ? m_white : m_black;

    const uint64_t flips = computeFlips(index, own, opp);
    if (flips == 0ULL)
        return false; // invalid move

    const uint64_t moveBit = 1ULL << index;
    own |= (moveBit | flips);
    opp &= ~flips;

    m_currentPlayer = opponent;
    return true;
}

bool OthelloState::hasValidMoves() const {
    return getValidMovesMask() != 0ULL;
}

bool OthelloState::isGameOver() const {
    if ((m_black | m_white) == ~0ULL)
        return true; // board is full
    return computeValidMoves(m_black, m_white) == 0ULL &&
           computeValidMoves(m_white, m_black) == 0ULL;
}

Player OthelloState::getWinner() const {
    int black = getBlackCount();
    int white = getWhiteCount();
    if (black > white)
        return Player::Black;
    if (white > black)
        return Player::White;
    return Player::None;
}

int OthelloState::getBlackCount() const {
    return std::popcount(m_black);
}

int OthelloState::getWhiteCount() const {
    return std::popcount(m_white);
}

Player OthelloState::currentPlayer() const {
    return m_currentPlayer;
}
uint64_t OthelloState::blackBoard() const {
    return m_black;
}
uint64_t OthelloState::whiteBoard() const {
    return m_white;
}

Player OthelloState::cellAt(int index) const {
    if (index < 0 || index >= 64)
        return Player::None;
    const uint64_t bit = 1ULL << index;
    if (m_black & bit)
        return Player::Black;
    if (m_white & bit)
        return Player::White;
    return Player::None;
}

int OthelloState::evaluate(Player perspective) const {
    if (perspective == Player::None)
        return 0;

    const uint64_t own = (perspective == Player::Black) ? m_black : m_white;
    const uint64_t opp = (perspective == Player::Black) ? m_white : m_black;

    const uint64_t ownMoves = computeValidMoves(own, opp);
    const uint64_t oppMoves = computeValidMoves(opp, own);

    if (ownMoves == 0ULL && oppMoves == 0ULL) {
        // 1. if game is over, count stone difference
        int diff = std::popcount(own) - std::popcount(opp);
        if (diff > 0)
            return 10000 + diff;
        if (diff < 0)
            return -10000 + diff;
        return 0;
    }

    // 2. count position weights
    int positionalScore = evalBoardMasks(own) - evalBoardMasks(opp);

    // 3. count possible moves for both players
    int ownMobility = std::popcount(ownMoves);
    int oppMobility = std::popcount(oppMoves);
    int mobilityScore = (ownMobility - oppMobility) * 12;

    // 4. Steindifferenz (im frühen/mittleren Spiel kaum gewichtet, da zu viele Steine oft schaden)
    int totalPieces = std::popcount(own | opp);
    int discWeight = (totalPieces > 48) ? 5 : 1;
    int discScore = (std::popcount(own) - std::popcount(opp)) * discWeight;

    return positionalScore + mobilityScore + discScore;
}

QString OthelloState::calculateCoordinate(int index) {
    const char col = static_cast<char>('A' + (index % BOARD_SIZE));
    const int row = (index / BOARD_SIZE) + 1;
    return u"%1%2"_s.arg(col).arg(row);
}
} // namespace gtv::game
