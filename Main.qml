pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "ui/components"
import "ui/theme"
import GameTreeVisualizer

Window {
    id: root

    visible: true
    width: 1280
    height: 820
    minimumWidth: 900
    minimumHeight: 620
    title: "GameTree Visualizer — Othello AI"
    color: Theme.bgGrid

    Behavior on color {
        ColorAnimation {
            duration: 150
        }
    }

    GameController {
        id: controller
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        TopBar {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            controller: controller
        }

        SplitView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Horizontal

            handle: Rectangle {
                implicitWidth: 4
                color: SplitHandle.hovered ? Theme.primary : Theme.surface0
                Behavior on color {
                    ColorAnimation { duration: 120 }
                }
            }

            Item {
                SplitView.fillWidth: true
                SplitView.minimumWidth: 360

                SearchTreeCanvas {
                    anchors.fill: parent
                    anchors.margins: 12
                    controller: controller
                }
            }

            BoardPanel {
                SplitView.preferredWidth: 500
                SplitView.minimumWidth: 360
                controller: controller
            }
        }

        StatusBar {
            Layout.fillWidth: true
            Layout.preferredHeight: 32
            controller: controller
        }
    }
}
