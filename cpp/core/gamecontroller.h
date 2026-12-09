#pragma once

#include "cpp/algorithms/igametreealgorithm.h"
#include "cpp/game/othellostate.h"
#include "cpp/model/gametreemodel.h"
#include "cpp/model/othelloboardmodel.h"

#include <QObject>
#include <QString>
#include <QTimer>
#include <qqmlintegration.h>

#include <memory>

namespace gtv::core {

class GameController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(gtv::model::OthelloBoardModel* boardModel READ boardModel CONSTANT)
    Q_PROPERTY(gtv::model::GameTreeModel* treeModel READ treeModel CONSTANT)

    Q_PROPERTY(gtv::game::Player currentPlayer READ currentPlayer NOTIFY gameStateChanged)
    Q_PROPERTY(int blackScore READ blackScore NOTIFY gameStateChanged)
    Q_PROPERTY(int whiteScore READ whiteScore NOTIFY gameStateChanged)
    Q_PROPERTY(bool isGameOver READ isGameOver NOTIFY gameStateChanged)
    Q_PROPERTY(bool isThinking READ isThinking NOTIFY thinkingChanged)
    Q_PROPERTY(QString statusText READ statusText NOTIFY gameStateChanged)

    Q_PROPERTY(AlgorithmType algorithmType READ algorithmType WRITE setAlgorithmType NOTIFY
                   algorithmSettingsChanged)
    Q_PROPERTY(
        int searchDepth READ searchDepth WRITE setSearchDepth NOTIFY algorithmSettingsChanged)
    Q_PROPERTY(int mctsIterations READ mctsIterations WRITE setMctsIterations NOTIFY
                   algorithmSettingsChanged)
    Q_PROPERTY(
        int stepDelayMs READ stepDelayMs WRITE setStepDelayMs NOTIFY algorithmSettingsChanged)

public:
    enum class AlgorithmType { Minimax = 0, AlphaBeta = 1, MCTS = 2 };
    Q_ENUM(AlgorithmType)

    explicit GameController(QObject* parent = nullptr);

    [[nodiscard]] gtv::model::OthelloBoardModel* boardModel() const;
    [[nodiscard]] gtv::model::GameTreeModel* treeModel() const;

    [[nodiscard]] gtv::game::Player currentPlayer() const;
    [[nodiscard]] int blackScore() const;
    [[nodiscard]] int whiteScore() const;
    [[nodiscard]] bool isGameOver() const;
    [[nodiscard]] bool isThinking() const;
    [[nodiscard]] const QString& statusText() const;

    [[nodiscard]] AlgorithmType algorithmType() const;
    void setAlgorithmType(AlgorithmType type);

    [[nodiscard]] int searchDepth() const;
    void setSearchDepth(int depth);

    [[nodiscard]] int mctsIterations() const;
    void setMctsIterations(int iterations);

    [[nodiscard]] int stepDelayMs() const;
    void setStepDelayMs(int delayMs);

    Q_INVOKABLE void newGame();
    Q_INVOKABLE void playHumanMove(int index);
    Q_INVOKABLE void previewNode(int nodeId);
    Q_INVOKABLE void clearPreview();
    Q_INVOKABLE void finishSearchNow();

signals:
    void gameStateChanged();
    void thinkingChanged();
    void algorithmSettingsChanged();
    void toast(const QString& message, int type);

private slots:
    void onSearchStep();

private:
    void rebuildAlgorithm();
    void advanceTurn();
    void syncBoard();

    gtv::game::OthelloState m_currentState{};
    gtv::model::OthelloBoardModel* m_boardModel{nullptr};
    gtv::model::GameTreeModel* m_treeModel{nullptr};
    std::unique_ptr<gtv::algo::IGameTreeAlgorithm> m_algorithm{};
    QTimer m_stepTimer;

    AlgorithmType m_algorithmType{AlgorithmType::AlphaBeta};
    int m_searchDepth{3};
    int m_mctsIterations{150};
    int m_stepDelayMs{120};

    int m_lastMove{-1};
    bool m_isGameOver{false};
    bool m_isThinking{false};
    QString m_statusText{};
};

} // namespace gtv::core
