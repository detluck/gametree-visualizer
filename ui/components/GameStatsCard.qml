pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import GameTreeVisualizer
import "../theme"

Rectangle {
    id: root

    required property GameController controller

    radius: 10
    color: Theme.bgBase
    border.color: Theme.surface0
    border.width: 1

    GridLayout {
        anchors.fill: parent
        anchors.margins: 12
        columns: 4
        columnSpacing: 12

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            StyledText {
                text: "TURN"
                font.pixelSize: 10
                color: Theme.textSub
            }

            StyledText {
                text: root.controller.isGameOver
                      ? "Finished"
                      : (root.controller.currentPlayer === Game.Black ? "Black (Human)" : "White (AI)")
                font.pixelSize: 13
                font.bold: true
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            StyledText {
                text: "SCORE"
                font.pixelSize: 10
                color: Theme.textSub
            }

            StyledText {
                text: root.controller.blackScore + " – " + root.controller.whiteScore
                font.pixelSize: 13
                font.bold: true
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            StyledText {
                text: "TREE NODES"
                font.pixelSize: 10
                color: Theme.textSub
            }

            StyledText {
                text: root.controller.treeModel.nodeCount.toString()
                font.pixelSize: 13
                font.bold: true
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            StyledText {
                text: "MAX DEPTH"
                font.pixelSize: 10
                color: Theme.textSub
            }

            StyledText {
                text: root.controller.treeModel.maxDepth.toString()
                font.pixelSize: 13
                font.bold: true
            }
        }
    }
}
