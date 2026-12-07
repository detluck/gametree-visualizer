#include "gamecontroller.h"

#include "cpp/algorithms/gametreenode.h"
#include "cpp/model/gametreemodel.h"
#include "cpp/model/othelloboardmodel.h"

#include <limits>
#include <utility>
#include <vector>

using namespace Qt::StringLiterals;

namespace {

constexpr int DEFAULT_TIMER_MS = 400;
constexpr int INIT_LAST_MOVE = -1;
constexpr int TOAST_INFO = 1;
constexpr int TOAST_WARNING = 2;
} // namespace

namespace gtv::core {

GameController::GameController(QObject* parent)
    : QObject{parent}, m_boardModel{new model::OthelloBoardModel{this}},
      m_treeModel{new model::GameTreeModel{this}} {
    m_stepTimer.setInterval(DEFAULT_TIMER_MS);
    connect(&m_stepTimer, &QTimer::timeout, this, &GameController::onSearchStep);
    newGame();
}

void GameController::newGame() {
    m_stepTimer.stop();
    m_isThinking = false;
    m_isGameOver = false;
    m_lastMove = INIT_LAST_MOVE;

    m_currentState.reset();
    m_treeModel->clear();
    syncBoard();

    m_statusText = u"Black's turn (Human)"_s;
    emit thinkingChanged();
    emit gameStateChanged();
}

void GameController::playHumanMove(int index) {
    if (m_isThinking || m_isGameOver || m_currentState.isGameOver()) {
        return;
    }
    if (m_currentState.currentPlayer() != gtv::game::Player::Black) {
        return;
    }
    if (!m_currentState.makeMove(index)) {
        emit toast(u"Invalid move"_s, TOAST_WARNING);
        return;
    }

    m_lastMove = index;
    m_treeModel->clear();
    advanceTurn();
}

void GameController::previewNode(int nodeId) {
    if (const auto* node = m_treeModel->nodeById(nodeId)) {
        m_boardModel->syncWithState(node->state, node->move);
    }
}

void GameController::clearPreview() {
    syncBoard();
}

void GameController::onSearchStep() {
    if (!m_isThinking || m_isGameOver || m_currentState.isGameOver()) {
        m_stepTimer.stop();
        if (m_isThinking) {
            m_isThinking = false;
            emit thinkingChanged();
        }
        return;
    }

    if (m_currentState.currentPlayer() != gtv::game::Player::White) {
        m_stepTimer.stop();
        m_isThinking = false;
        emit thinkingChanged();
        return;
    }

    const std::vector<int> moves = m_currentState.getValidMoves();
    if (moves.empty()) {
        m_stepTimer.stop();
        advanceTurn();
        return;
    }

    std::vector<gtv::algo::GameTreeNode> nodes;
    nodes.reserve(moves.size() + 1);

    nodes.push_back(gtv::algo::GameTreeNode{
        .id = 0,
        .parentId = -1,
        .move = -1,
        .depth = 0,
        .state = m_currentState,
    });

    int bestMove = moves.front();
    int bestScore = std::numeric_limits<int>::min();
    std::size_t bestNodeIdx = 1;

    for (std::size_t i = 0; i < moves.size(); ++i) {
        const int move = moves[i];
        gtv::game::OthelloState nextState = m_currentState;
        [[maybe_unused]] const bool moved = nextState.makeMove(move);
        const int score = nextState.evaluate(gtv::game::Player::White);

        nodes.push_back(gtv::algo::GameTreeNode{
            .id = static_cast<int>(i + 1),
            .parentId = 0,
            .move = move,
            .depth = 1,
            .state = nextState,
            .value = static_cast<double>(score),
        });

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
            bestNodeIdx = i + 1;
        }
    }

    nodes[0].value = static_cast<double>(bestScore);
    nodes[0].isBestPath = true;
    nodes[bestNodeIdx].isBestPath = true;
    m_treeModel->setNodes(std::move(nodes));

    if (m_currentState.makeMove(bestMove)) {
        m_lastMove = bestMove;
    }

    m_stepTimer.stop();
    advanceTurn();
}

void GameController::advanceTurn() {
    if (m_currentState.isGameOver()) {
        m_stepTimer.stop();
        m_isThinking = false;
        m_isGameOver = true;

        const int black = blackScore();
        const int white = whiteScore();
        const gtv::game::Player winner = m_currentState.getWinner();
        if (winner == gtv::game::Player::Black) {
            m_statusText = u"Game Over — Black wins (%1–%2)"_s.arg(black).arg(white);
        } else if (winner == gtv::game::Player::White) {
            m_statusText = u"Game Over — White wins (%1–%2)"_s.arg(black).arg(white);
        } else {
            m_statusText = u"Game Over — Draw (%1–%2)"_s.arg(black).arg(white);
        }

        syncBoard();
        emit thinkingChanged();
        emit gameStateChanged();
        emit toast(m_statusText, TOAST_INFO);
        return;
    }

    if (!m_currentState.hasValidMoves()) {
        const gtv::game::Player skipped = m_currentState.currentPlayer();
        [[maybe_unused]] const bool passed = m_currentState.makeMove(-1);
        const QString playerName = (skipped == gtv::game::Player::Black) ? u"Black"_s : u"White"_s;
        emit toast(u"%1 has no valid moves — passing turn"_s.arg(playerName), TOAST_INFO);
    }

    syncBoard();

    if (m_currentState.currentPlayer() == gtv::game::Player::Black) {
        m_isThinking = false;
        m_stepTimer.stop();
        m_statusText = u"Black's turn (Human)"_s;
    } else {
        m_isThinking = true;
        m_statusText = u"White's turn (AI thinking...)"_s;
        m_stepTimer.start();
    }

    emit thinkingChanged();
    emit gameStateChanged();
}

void GameController::syncBoard() {
    m_boardModel->syncWithState(m_currentState, m_lastMove);
}

} // namespace gtv::core
