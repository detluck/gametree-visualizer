#include "gametreemodel.h"

#include "cpp/algorithms/gametreenode.h"

#include <algorithm>

using namespace gtv::algo;
using namespace Qt::Literals::StringLiterals;

namespace gtv::model {

GameTreeModel::GameTreeModel(QObject* parent) : QAbstractListModel(parent) {}

int GameTreeModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : nodeCount();
}

QVariant GameTreeModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_nodes.size()) {
        return QVariant();
    }

    const GameTreeNode& node = m_nodes[index.row()];

    switch (role) {
        case IdRole:
            return node.id;
        case ParentIdRole:
            return node.parentId;
        case MoveLabelRole:
            return game::OthelloState::calculateCoordinate(node.move);
        case DepthRole:
            return node.depth;
        case PlayerRole:
            return QVariant::fromValue(node.state.currentPlayer());
        case ValueRole:
            return node.value;
        case VisitsRole:
            return node.visits;
        case Ucb1Role:
            return node.ucb1Score;
        case AlphaRole:
            return node.alpha;
        case BetaRole:
            return node.beta;
        case IsPrunedRole:
            return node.isPruned;
        case IsBestPathRole:
            return node.isBestPath;
        case IsActiveRole:
            return node.isActive;
        case XRole:
            return node.x;
        case YRole:
            return node.y;
        case ParentXRole:
            if (const auto* parent = nodeById(node.parentId)) {
                return parent->x;
            }
            return node.x;
        case ParentYRole:
            if (const auto* parent = nodeById(node.parentId)) {
                return parent->y;
            }
            return node.y;
        default:
            return QVariant();
    }
}

QHash<int, QByteArray> GameTreeModel::roleNames() const {
    return {{IdRole, "nodeId"_ba},
            {ParentIdRole, "parentId"_ba},
            {MoveLabelRole, "moveLabel"_ba},
            {DepthRole, "depth"_ba},
            {PlayerRole, "player"_ba},
            {ValueRole, "value"_ba},
            {VisitsRole, "visits"_ba},
            {Ucb1Role, "ucb1Score"_ba},
            {AlphaRole, "alpha"_ba},
            {BetaRole, "beta"_ba},
            {IsPrunedRole, "isPruned"_ba},
            {IsBestPathRole, "isBestPath"_ba},
            {IsActiveRole, "isActive"_ba},
            {XRole, "nodeX"_ba},
            {YRole, "nodeY"_ba},
            {ParentXRole, "parentX"_ba},
            {ParentYRole, "parentY"_ba}};
}

void GameTreeModel::setNodes(std::vector<gtv::algo::GameTreeNode> nodes) {
    beginResetModel();
    m_nodes = std::move(nodes);
    computeLayout();
    endResetModel();
    emit treeChanged();
}

void GameTreeModel::clear() {
    if (m_nodes.empty()) {
        return;
    }
    beginResetModel();
    m_nodes.clear();
    m_maxDepth = 0;
    endResetModel();
    emit treeChanged();
}

const GameTreeNode* GameTreeModel::nodeById(int id) const {
    if (id < 0) {
        return nullptr;
    }

    const auto idx = static_cast<std::size_t>(id);
    if (idx < m_nodes.size() && m_nodes[idx].id == id) {
        return &m_nodes[idx]; // O(1) fast path
    }

    // fallback if nodes were reordered or filtered
    auto it = std::ranges::find(m_nodes, id, &GameTreeNode::id);
    return (it != m_nodes.end()) ? &(*it) : nullptr;
}

void GameTreeModel::computeLayout() {
    m_maxDepth = 0;
    if (m_nodes.empty()) {
        return;
    }

    for (const auto& node : m_nodes) {
        if (node.depth > m_maxDepth) {
            m_maxDepth = node.depth;
        }
    }

    // group node indices by depth level
    std::vector<std::vector<std::size_t>> levels(static_cast<std::size_t>(m_maxDepth) + 1);
    for (std::size_t i = 0; i < m_nodes.size(); ++i) {
        const auto d = static_cast<std::size_t>(std::max(0, m_nodes[i].depth));
        levels[d].push_back(i);
    }

    // assign normalized coordinates
    const double totalLevels = static_cast<double>(m_maxDepth + 1);
    for (std::size_t d = 0; d < levels.size(); ++d) {
        const auto& row = levels[d];
        const double y = (static_cast<double>(d) + 0.5) / totalLevels;
        const double count = static_cast<double>(row.size());

        for (std::size_t i = 0; i < row.size(); ++i) {
            auto& node = m_nodes[row[i]];
            node.x = (static_cast<double>(i) + 1.0) / (count + 1.0);
            node.y = y;
        }
    }
}

} // namespace gtv::model
