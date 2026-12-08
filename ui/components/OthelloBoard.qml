pragma ComponentBehavior: Bound
import QtQuick
import GameTreeVisualizer
import "../theme"

Item {
    id: root

    required property GameController controller

    readonly property real boardSide: Math.max(0, Math.min(width, height))

    Rectangle {
        id: boardFrame
        width: root.boardSide
        height: root.boardSide
        anchors.centerIn: parent
        radius: 10
        color: Theme.surface0
        border.color: Theme.surface1
        border.width: 2

        Grid {
            id: boardGrid
            anchors.fill: parent
            anchors.margins: 8
            columns: 8
            rows: 8
            spacing: 2

            readonly property real cellSize: (width - spacing * 7) / 8

            Repeater {
                model: root.controller.boardModel

                delegate: Rectangle {
                    id: cell

                    required property int index
                    required property int piece
                    required property bool isValidMove
                    required property bool isLastMove
                    required property string coordinateLabel

                    readonly property bool isHumanTurn: !root.controller.isThinking && !root.controller.isGameOver
                    readonly property bool canPlay: isValidMove && isHumanTurn && piece === Game.None

                    width: boardGrid.cellSize
                    height: boardGrid.cellSize
                    radius: 4
                    color: {
                        const row = Math.floor(index / 8)
                        const col = index % 8
                        const alt = (row + col) % 2 === 0
                        if (cellMouse.containsMouse && canPlay) {
                            return Theme.surface2
                        }
                        return alt ? (Theme.isDark ? "#1e3a2f" : "#2f6f4e")
                                   : (Theme.isDark ? "#193127" : "#286144")
                    }
                    border.width: isLastMove ? 2 : 0
                    border.color: Theme.path

                    Behavior on color {
                        ColorAnimation { duration: 120 }
                    }

                    // Disc
                    Rectangle {
                        id: disc
                        anchors.centerIn: parent
                        width: parent.width * 0.76
                        height: parent.height * 0.76
                        radius: width / 2
                        visible: cell.piece !== Game.None
                        color: cell.piece === Game.Black ? "#11111b" : "#f5f5f5"
                        border.width: 2
                        border.color: cell.piece === Game.Black ? "#45475a" : "#9399b2"

                        Behavior on color {
                            ColorAnimation { duration: 150 }
                        }

                        // Last move dot on placed disc
                        Rectangle {
                            anchors.centerIn: parent
                            width: parent.width * 0.24
                            height: parent.height * 0.24
                            radius: width / 2
                            visible: cell.isLastMove
                            color: Theme.path
                        }
                    }

                    // Valid move hint dot
                    Rectangle {
                        anchors.centerIn: parent
                        width: cellMouse.containsMouse ? parent.width * 0.34 : parent.width * 0.26
                        height: width
                        radius: width / 2
                        visible: cell.canPlay
                        color: Theme.primary
                        opacity: cellMouse.containsMouse ? 0.95 : 0.65

                        Behavior on width {
                            NumberAnimation { duration: 100 }
                        }
                    }

                    MouseArea {
                        id: cellMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: cell.canPlay ? Qt.PointingHandCursor : Qt.ArrowCursor
                        onClicked: {
                            if (cell.canPlay) {
                                root.controller.playHumanMove(cell.index)
                            }
                        }
                    }
                }
            }
        }
    }
}
