#include "gamecontroller.h"

#include "cpp/algorithms/mcts.h"
#include "cpp/algorithms/minimax.h"

#include <algorithm>

using namespace Qt::StringLiterals;

namespace {
constexpr int INIT_LAST_MOVE = -1;
constexpr int TOAST_INFO = 1;
constexpr int TOAST_WARNING = 2;
} // namespace

namespace gtv::core {

GameController::GameController(QObject* parent)
    : QObject{parent}, m_boardModel{new model::OthelloBoardModel{this}},
      m_treeModel{new model::GameTreeModel{this}} {
    m_stepTimer.setInterval(m_stepDelayMs);
    connect(&m_stepTimer, &QTimer::timeout, this, &GameController::onSearchStep);
    rebuildAlgorithm();
    newGame();
}

model::OthelloBoardModel* GameController::boardModel() const {
    return m_boardModel;
}

model::GameTreeModel* GameController::treeModel() const {
    return m_treeModel;
}

gtv::game::Player GameController::currentPlayer() const {
    return m_currentState.currentPlayer();
}

int GameController::blackScore() const {
    return m_currentState.blackBoard();
}

int GameController::whiteScore() const {
    return m_currentState.whiteBoard();
}

bool GameController::isGameOver() const {
    return m_isGameOver;
}

bool GameController::isThinking() const {
    return m_isThinking;
}

const QString& GameController::statusText() const {
    return m_statusText;
}

GameController::AlgorithmType GameController::algorithmType() const {
    return m_algorithmType;
}

void GameController::setAlgorithmType(AlgorithmType type) {
    if (m_algorithmType == type) {
        return;
    }
    m_algorithmType = type;
    if (!m_isThinking) {
        rebuildAlgorithm();
    }
    emit algorithmSettingsChanged();
}

int GameController::searchDepth() const {
    return m_searchDepth;
}

void GameController::setSearchDepth(int depth) {
    const int clamped = std::clamp(depth, 1, 6);
    if (m_searchDepth == clamped) {
        return;
    }
    m_searchDepth = clamped;
    if (!m_isThinking) {
        rebuildAlgorithm();
    }
    emit algorithmSettingsChanged();
}

int GameController::mctsIterations() const {
    return m_mctsIterations;
}

void GameController::setMctsIterations(int iterations) {
    const int clamped = std::clamp(iterations, 10, 1000);
    if (m_mctsIterations == clamped) {
        return;
    }
    m_mctsIterations = clamped;
    if (!m_isThinking) {
        rebuildAlgorithm();
    }
    emit algorithmSettingsChanged();
}

int GameController::stepDelayMs() const {
    return m_stepDelayMs;
}

void GameController::setStepDelayMs(int delayMs) {
    const int clamped = std::clamp(delayMs, 0, 1000);
    if (m_stepDelayMs == clamped) {
        return;
    }
    m_stepDelayMs = clamped;
    m_stepTimer.setInterval(m_stepDelayMs);
    emit algorithmSettingsChanged();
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

void GameController::finishSearchNow() {
    if (!m_isThinking || m_isGameOver || !m_algorithm) {
        return;
    }

    m_stepTimer.stop();
    while (m_algorithm->step()) {
    }
    m_treeModel->setNodes(m_algorithm->nodes());

    const int bestMove = m_algorithm->bestMove();
    if (bestMove >= 0 && m_currentState.makeMove(bestMove)) {
        m_lastMove = bestMove;
    }
    advanceTurn();
}

void GameController::onSearchStep() {
    if (!m_isThinking || m_isGameOver || !m_algorithm) {
        m_stepTimer.stop();
        return;
    }

    const int stepsPerTick = (m_stepDelayMs == 0) ? 150 : 1;

    bool hasMoreSteps = true;
    for (int i = 0; i < stepsPerTick && hasMoreSteps; ++i) {
        hasMoreSteps = m_algorithm->step();
    }

    m_treeModel->setNodes(m_algorithm->nodes());

    if (!hasMoreSteps) {
        m_stepTimer.stop();
        const int bestMove = m_algorithm->bestMove();
        if (bestMove >= 0 && m_currentState.makeMove(bestMove)) {
            m_lastMove = bestMove;
        }
        advanceTurn();
    }
}

void GameController::rebuildAlgorithm() {
    switch (m_algorithmType) {
        case AlgorithmType::Minimax:
            m_algorithm = std::make_unique<gtv::algo::MinimaxAlgorithm>(m_searchDepth, false);
            break;
        case AlgorithmType::AlphaBeta:
            m_algorithm = std::make_unique<gtv::algo::MinimaxAlgorithm>(m_searchDepth, true);
            break;
        case AlgorithmType::MCTS:
            m_algorithm = std::make_unique<gtv::algo::MctsAlgorithm>(m_mctsIterations);
            break;
    }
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
        rebuildAlgorithm();
        m_algorithm->startSearch(m_currentState);
        m_treeModel->setNodes(m_algorithm->nodes());
        m_statusText = u"White's turn (%1 thinking...)"_s.arg(m_algorithm->name());
        m_stepTimer.start();
    }

    emit thinkingChanged();
    emit gameStateChanged();
}

void GameController::syncBoard() {
    m_boardModel->syncWithState(m_currentState, m_lastMove);
}

} // namespace gtv::core
