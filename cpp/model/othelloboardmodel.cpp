#include "othelloboardmodel.h"

using namespace Qt::StringLiterals;

namespace gtv::model {

OthelloBoardModel::OthelloBoardModel(QObject* parent) : QAbstractListModel(parent) {
    for (int i = 0; i < CELL_COUNT; ++i) {
        m_cells[i].coordinateLabel = calculateCoordinate(i);
    }
}

QString OthelloBoardModel::calculateCoordinate(int index) {
    const char col = static_cast<char>('A' + (index % BOARD_SIZE));
    const int row = (index / BOARD_SIZE) + 1;
    return QString("%1%2").arg(col).arg(row);
}

int OthelloBoardModel::rowCount(const QModelIndex& parent) const {
    return CELL_COUNT;
}

QVariant OthelloBoardModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= CELL_COUNT) {
        return QVariant();
    }

    const CellData& cell = m_cells[index.row()];

    switch (role) {
        case Roles::PieceRole:
            return QVariant::fromValue(cell.piece);
        case Roles::IsLastMoveRole:
            return QVariant::fromValue(cell.isLastMove);
        case Roles::IsValidMoveRole:
            return QVariant::fromValue(cell.isValidMove);
        case Roles::CoordinateLabelRole:
            return cell.coordinateLabel;
        default:
            return QVariant();
    }
}

QHash<int, QByteArray> OthelloBoardModel::roleNames() const {
    return {{Roles::PieceRole, "piece"_ba},
            {Roles::IsLastMoveRole, "isLastMove"_ba},
            {Roles::IsValidMoveRole, "isValidMove"_ba},
            {Roles::CoordinateLabelRole, "coordinateLabel"_ba}};
}

void OthelloBoardModel::syncWithState(const gtv::game::OthelloState& state, int lastMove) {
    const uint64_t validMask = state.getValidMovesMask();
    const uint64_t black = state.blackBoard();
    const uint64_t white = state.whiteBoard();

    for (int i = 0; i < CELL_COUNT; ++i) {
        const uint64_t bit = 1ULL << i;
        m_cells[i].piece = (black & bit)   ? gtv::game::Player::Black
                           : (white & bit) ? gtv::game::Player::White
                                           : gtv::game::Player::None;
        m_cells[i].isValidMove = (validMask & bit) != 0ULL;
        m_cells[i].isLastMove = (i == lastMove);
    }
    emit dataChanged(index(0),
                     index(CELL_COUNT - 1),
                     {Roles::PieceRole, Roles::IsValidMoveRole, Roles::IsLastMoveRole});
}

} // namespace gtv::model
