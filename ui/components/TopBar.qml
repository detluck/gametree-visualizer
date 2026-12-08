pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import GameTreeVisualizer
import "../theme"

Rectangle {
    id: root

    required property GameController controller

    color: Theme.bgBase

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 16
        spacing: 16

        StyledText {
            text: "GameTree Visualizer"
            font.pixelSize: 18
            font.bold: true
            color: Theme.primary
        }

        Rectangle {
            Layout.preferredWidth: 1
            Layout.fillHeight: true
            Layout.topMargin: 12
            Layout.bottomMargin: 12
            color: Theme.surface0
        }

        Rectangle {
            Layout.preferredHeight: 34
            Layout.preferredWidth: statusLabel.implicitWidth + 24
            radius: 8
            color: Theme.surface0

            StyledText {
                id: statusLabel
                anchors.centerIn: parent
                text: root.controller.statusText
                font.pixelSize: 13
                color: root.controller.isThinking ? Theme.warning : Theme.textMain
            }
        }

        Item {
            Layout.fillWidth: true
        }

        // Black score pill
        Rectangle {
            Layout.preferredHeight: 34
            Layout.preferredWidth: blackRow.implicitWidth + 20
            radius: 8
            color: Theme.surface0
            border.width: root.controller.currentPlayer === Game.Black && !root.controller.isGameOver ? 2 : 0
            border.color: Theme.primary

            RowLayout {
                id: blackRow
                anchors.centerIn: parent
                spacing: 8

                Rectangle {
                    Layout.preferredWidth: 14
                    Layout.preferredHeight: 14
                    radius: 7
                    color: "#11111b"
                    border.width: 1
                    border.color: "#45475a"
                }

                StyledText {
                    text: "Black: " + root.controller.blackScore
                    font.pixelSize: 13
                    font.bold: true
                }
            }
        }

        // White score pill
        Rectangle {
            Layout.preferredHeight: 34
            Layout.preferredWidth: whiteRow.implicitWidth + 20
            radius: 8
            color: Theme.surface0
            border.width: root.controller.currentPlayer === Game.White && !root.controller.isGameOver ? 2 : 0
            border.color: Theme.primary

            RowLayout {
                id: whiteRow
                anchors.centerIn: parent
                spacing: 8

                Rectangle {
                    Layout.preferredWidth: 14
                    Layout.preferredHeight: 14
                    radius: 7
                    color: "#f5f5f5"
                    border.width: 1
                    border.color: "#9399b2"
                }

                StyledText {
                    text: "White: " + root.controller.whiteScore
                    font.pixelSize: 13
                    font.bold: true
                }
            }
        }

        StyledButton {
            text: "New Game"
            svgPath: "../assets/svgs/clean.svg"
            iconSize: 18
            fontSize: 13
            radius: 8
            Layout.preferredHeight: 36
            onClicked: root.controller.newGame()
        }
    }
}
