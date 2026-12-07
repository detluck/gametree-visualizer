#pragma once

#include "cpp/algorithms/gametreenode.h"

#include <QAbstractListModel>
#include <QHash>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

#include <vector>

namespace gtv::model {

class GameTreeModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Owned by GameController")
    Q_PROPERTY(int nodeCount READ nodeCount NOTIFY treeChanged)
    Q_PROPERTY(int maxDepth READ maxDepth NOTIFY treeChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        ParentIdRole,
        MoveLabelRole,
        DepthRole,
        PlayerRole,
        ValueRole,
        VisitsRole,
        Ucb1Role,
        AlphaRole,
        BetaRole,
        IsPrunedRole,
        IsBestPathRole,
        IsActiveRole,
        XRole,
        YRole,
        ParentXRole,
        ParentYRole
    };
    Q_ENUM(Roles)

    explicit GameTreeModel(QObject* parent = nullptr);

    [[nodiscard]] int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index,
                                int role = Qt::DisplayRole) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    [[nodiscard]] const gtv::algo::GameTreeNode* nodeById(int id) const;

    void setNodes(std::vector<gtv::algo::GameTreeNode> nodes);
    void clear();

    [[nodiscard]] int nodeCount() const {
        return static_cast<int>(m_nodes.size());
    }
    [[nodiscard]] int maxDepth() const {
        return m_maxDepth;
    }

signals:
    void treeChanged();

private:
    void computeLayout();

    std::vector<gtv::algo::GameTreeNode> m_nodes;
    int m_maxDepth{0};
};

} // namespace gtv::model
