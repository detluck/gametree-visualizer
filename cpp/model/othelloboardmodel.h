#pragma once

#include "cpp/game/othellostate.h"

#include <QAbstractListModel>
#include <QHash>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

#include <array>

namespace gtv::model {

class OthelloBoardModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Owned by GameController")

    Q_PROPERTY(int width READ width CONSTANT)
    Q_PROPERTY(int height READ height CONSTANT)
public:
    enum Roles {
        PieceRole = Qt::UserRole + 1,
        IsValidMoveRole,
        IsLastMoveRole,
        CoordinateLabelRole
    };
    Q_ENUM(Roles)

    static constexpr int BOARD_SIZE = 8;
    static constexpr int CELL_COUNT = BOARD_SIZE * BOARD_SIZE;

    explicit OthelloBoardModel(QObject* parent = nullptr);

    [[nodiscard]] int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index,
                                int role = Qt::DisplayRole) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    void syncWithState(const gtv::game::OthelloState& state, int lastMove = -1);

    [[nodiscard]] static int width() noexcept {
        return BOARD_SIZE;
    }

    [[nodiscard]] static int height() noexcept {
        return BOARD_SIZE;
    }

private:
    struct CellData {
        gtv::game::Player piece{gtv::game::Player::None};
        bool isValidMove{false};
        bool isLastMove{false};
        QString coordinateLabel{""};
    };

    std::array<CellData, CELL_COUNT> m_cells{};
};
} // namespace gtv::model
