#pragma once

#include "cpp/game/othellostate.h"
#include "cpp/model/gametreemodel.h"
#include "cpp/model/othelloboardmodel.h"

#include <QObject>
#include <QString>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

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

public:
    explicit GameController(QObject* parent = nullptr);

    Q_INVOKABLE void newGame();
    Q_INVOKABLE void playHumanMove(int index);
    Q_INVOKABLE void previewNode(int nodeId);
    Q_INVOKABLE void clearPreview();

    [[nodiscard]] gtv::model::OthelloBoardModel* boardModel() const {
        return m_boardModel;
    }
    [[nodiscard]] gtv::model::GameTreeModel* treeModel() const {
        return m_treeModel;
    }

    [[nodiscard]] gtv::game::Player currentPlayer() const {
        return m_currentState.currentPlayer();
    }
    [[nodiscard]] int blackScore() const {
        return m_currentState.getBlackCount();
    }
    [[nodiscard]] int whiteScore() const {
        return m_currentState.getWhiteCount();
    }
    [[nodiscard]] bool isGameOver() const {
        return m_isGameOver;
    }
    [[nodiscard]] bool isThinking() const {
        return m_isThinking;
    }
    [[nodiscard]] const QString& statusText() const {
        return m_statusText;
    }

signals:
    void gameStateChanged();
    void thinkingChanged();
    void toast(const QString& message, int level);

private slots:
    void onSearchStep();

private:
    void advanceTurn();
    void syncBoard();

    gtv::game::OthelloState m_currentState{};
    gtv::model::OthelloBoardModel* m_boardModel{nullptr};
    gtv::model::GameTreeModel* m_treeModel{nullptr};
    QTimer m_stepTimer{};

    int m_lastMove{-1};
    bool m_isGameOver{false};
    bool m_isThinking{false};
    QString m_statusText{};
};

} // namespace gtv::core
