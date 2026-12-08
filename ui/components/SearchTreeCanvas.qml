pragma ComponentBehavior: Bound
import QtQuick
import GameTreeVisualizer
import "../theme"

Rectangle {
    id: root

    required property GameController controller

    color: Theme.bgGrid
    radius: 10
    border.color: Theme.surface0
    border.width: 1
    clip: true

    Behavior on color {
        ColorAnimation { duration: 150 }
    }

    Canvas {
        id: edgeCanvas
        anchors.fill: parent

        onWidthChanged: requestPaint()
        onHeightChanged: requestPaint()

        Connections {
            target: root.controller.treeModel
            function onTreeChanged() {
                edgeCanvas.requestPaint()
            }
        }

        Connections {
            target: Theme
            function onIsDarkChanged() {
                edgeCanvas.requestPaint()
            }
        }

        onPaint: {
            const ctx = getContext("2d")
            ctx.clearRect(0, 0, width, height)

            const model = root.controller.treeModel
            const count = model.rowCount()
            if (count <= 0) {
                return
            }

            const parentIdRole = GameTreeModel.ParentIdRole
            const xRole = GameTreeModel.XRole
            const yRole = GameTreeModel.YRole
            const parentXRole = GameTreeModel.ParentXRole
            const parentYRole = GameTreeModel.ParentYRole
            const isBestPathRole = GameTreeModel.IsBestPathRole
            const isPrunedRole = GameTreeModel.IsPrunedRole

            for (let i = 0; i < count; ++i) {
                const idx = model.index(i, 0)
                const parentId = model.data(idx, parentIdRole)
                if (parentId < 0) {
                    continue
                }

                const x1 = model.data(idx, parentXRole) * width
                const y1 = model.data(idx, parentYRole) * height
                const x2 = model.data(idx, xRole) * width
                const y2 = model.data(idx, yRole) * height
                const best = model.data(idx, isBestPathRole)
                const pruned = model.data(idx, isPrunedRole)

                ctx.beginPath()
                ctx.moveTo(x1, y1)
                ctx.lineTo(x2, y2)
                ctx.lineWidth = best ? 3.0 : 1.5
                ctx.strokeStyle = best ? Theme.path.toString()
                                       : (pruned ? Theme.error.toString() : Theme.surface2.toString())
                ctx.stroke()
            }
        }
    }

    Item {
        id: nodesLayer
        anchors.fill: parent

        Repeater {
            model: root.controller.treeModel

            delegate: Rectangle {
                id: nodeBadge

                required property int nodeId
                required property int parentId
                required property string moveLabel
                required property int depth
                required property int player
                required property double value
                required property bool isPruned
                required property bool isBestPath
                required property bool isActive
                required property double nodeX
                required property double nodeY
                required property double parentX
                required property double parentY

                width: 68
                height: 44
                radius: 8
                x: nodeX * nodesLayer.width - width / 2
                y: nodeY * nodesLayer.height - height / 2

                color: nodeMouse.containsMouse ? Theme.surface1
                                               : (isBestPath ? Theme.surface1 : Theme.surface0)
                border.width: (isBestPath || isActive || nodeMouse.containsMouse) ? 2 : 1
                border.color: isBestPath ? Theme.path
                                         : (isActive ? Theme.primary
                                                     : (isPruned ? Theme.error : Theme.surface2))

                Behavior on color {
                    ColorAnimation { duration: 120 }
                }

                Column {
                    anchors.centerIn: parent
                    spacing: 2

                    StyledText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: 12
                        font.bold: true
                        text: nodeBadge.parentId < 0 ? "ROOT" : nodeBadge.moveLabel
                        color: nodeBadge.isBestPath ? Theme.path : Theme.textMain
                    }

                    StyledText {
                        anchors.horizontalCenter: parent.horizontalCenter
                        font.pixelSize: 11
                        text: nodeBadge.value.toFixed(0)
                        color: Theme.textSub
                    }
                }

                MouseArea {
                    id: nodeMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onEntered: root.controller.previewNode(nodeBadge.nodeId)
                    onExited: root.controller.clearPreview()
                }
            }
        }
    }

    StyledText {
        anchors.centerIn: parent
        visible: root.controller.treeModel.nodeCount === 0
        text: "Play a move to visualize the AI search tree"
        color: Theme.textSub
        font.pixelSize: 14
    }
}
