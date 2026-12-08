pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import GameTreeVisualizer
import "../theme"

Rectangle {
    id: root

    required property GameController controller

    property real zoom: 1.0
    readonly property real minZoom: 0.4
    readonly property real maxZoom: 2.5

    // Give each node enough horizontal/vertical room so badges never overlap
    readonly property int nodeCount: root.controller.treeModel.nodeCount
    readonly property real baseWidth: Math.max(flickable.width, root.nodeCount * 42)
    readonly property real baseHeight: Math.max(flickable.height, 560)

    color: Theme.bgGrid
    radius: 10
    border.color: Theme.surface0
    border.width: 1
    clip: true

    Behavior on color {
        ColorAnimation {
            duration: 150
        }
    }

    function centerOnRoot() {
        flickable.contentX = Math.max(0, (treeContent.width - flickable.width) * 0.5);
        flickable.contentY = 0;
    }

    Connections {
        target: root.controller.treeModel
        function onTreeChanged() {
            edgeCanvas.requestPaint();
            if (root.nodeCount <= 1) {
                root.centerOnRoot();
            }
        }
    }

    Flickable {
        id: flickable
        anchors.fill: parent
        contentWidth: treeContent.width
        contentHeight: treeContent.height
        boundsBehavior: Flickable.StopAtBounds
        clip: true

        ScrollBar.horizontal: ScrollBar {
            policy: ScrollBar.AsNeeded
        }
        ScrollBar.vertical: ScrollBar {
            policy: ScrollBar.AsNeeded
        }

        WheelHandler {
            acceptedModifiers: Qt.ControlModifier
            onWheel: event => {
                const oldZoom = root.zoom;
                const factor = event.angleDelta.y > 0 ? 1.15 : (1.0 / 1.15);
                const nextZoom = Math.max(root.minZoom, Math.min(root.maxZoom, oldZoom * factor));
                if (nextZoom === oldZoom) {
                    return;
                }

                // Zoom toward mouse cursor position
                const mouseX = event.x + flickable.contentX;
                const mouseY = event.y + flickable.contentY;
                const ratio = nextZoom / oldZoom;

                root.zoom = nextZoom;
                flickable.contentX = Math.max(0, Math.min(treeContent.width - flickable.width, mouseX * ratio - event.x));
                flickable.contentY = Math.max(0, Math.min(treeContent.height - flickable.height, mouseY * ratio - event.y));
            }
        }

        Item {
            id: treeContent
            width: root.baseWidth * root.zoom
            height: root.baseHeight * root.zoom

            onWidthChanged: edgeCanvas.requestPaint()
            onHeightChanged: edgeCanvas.requestPaint()

            Canvas {
                id: edgeCanvas
                anchors.fill: parent

                Connections {
                    target: Theme
                    function onIsDarkChanged() {
                        edgeCanvas.requestPaint();
                    }
                }

                onPaint: {
                    const ctx = getContext("2d");
                    ctx.clearRect(0, 0, width, height);

                    const model = root.controller.treeModel;
                    const count = model.rowCount();
                    if (count <= 0) {
                        return;
                    }

                    const parentIdRole = GameTreeModel.ParentIdRole;
                    const xRole = GameTreeModel.XRole;
                    const yRole = GameTreeModel.YRole;
                    const parentXRole = GameTreeModel.ParentXRole;
                    const parentYRole = GameTreeModel.ParentYRole;
                    const isBestPathRole = GameTreeModel.IsBestPathRole;
                    const isPrunedRole = GameTreeModel.IsPrunedRole;

                    for (let i = 0; i < count; ++i) {
                        const idx = model.index(i, 0);
                        const parentId = model.data(idx, parentIdRole);
                        if (parentId < 0) {
                            continue;
                        }

                        const x1 = model.data(idx, parentXRole) * width;
                        const y1 = model.data(idx, parentYRole) * height;
                        const x2 = model.data(idx, xRole) * width;
                        const y2 = model.data(idx, yRole) * height;
                        const best = model.data(idx, isBestPathRole);
                        const pruned = model.data(idx, isPrunedRole);

                        ctx.beginPath();
                        ctx.moveTo(x1, y1);
                        ctx.lineTo(x2, y2);
                        ctx.lineWidth = best ? 3.0 : 1.5;
                        ctx.strokeStyle = best ? Theme.path.toString() : (pruned ? Theme.error.toString() : Theme.surface2.toString());
                        ctx.stroke();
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
                        x: nodeBadge.nodeX * nodesLayer.width - width / 2
                        y: nodeBadge.nodeY * nodesLayer.height - height / 2

                        color: nodeMouse.containsMouse ? Theme.surface1 : (nodeBadge.isBestPath ? Theme.surface1 : Theme.surface0)
                        border.width: (nodeBadge.isBestPath || nodeBadge.isActive || nodeMouse.containsMouse) ? 2 : 1
                        border.color: nodeBadge.isBestPath ? Theme.path : (nodeBadge.isActive ? Theme.primary : (nodeBadge.isPruned ? Theme.error : Theme.surface2))

                        Behavior on color {
                            ColorAnimation {
                                duration: 120
                            }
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
        }
    }

    Row {
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 12
        spacing: 6
        visible: root.nodeCount > 0

        StyledButton {
            text: "-"
            implicitWidth: 32
            implicitHeight: 32
            onClicked: root.zoom = Math.max(root.minZoom, root.zoom / 1.2)
        }

        StyledButton {
            text: Math.round(root.zoom * 100) + "%"
            implicitWidth: 56
            implicitHeight: 32
            onClicked: {
                root.zoom = 1.0;
                root.centerOnRoot();
            }
        }

        StyledButton {
            text: "+"
            implicitWidth: 32
            implicitHeight: 32
            onClicked: root.zoom = Math.min(root.maxZoom, root.zoom * 1.2)
        }
    }

    StyledText {
        anchors.centerIn: parent
        visible: root.nodeCount === 0
        text: "Play a move to visualize the AI search tree"
        color: Theme.textSub
        font.pixelSize: 14
    }
}
