pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import GameTreeVisualizer
import "../theme"

Rectangle {
    id: root

    required property GameController controller

    color: Theme.bgMantle

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 14
        spacing: 12

        GameStatsCard {
            Layout.fillWidth: true
            Layout.preferredHeight: 74
            controller: root.controller
        }

        OthelloBoard {
            Layout.fillWidth: true
            Layout.fillHeight: true
            controller: root.controller
        }
    }
}
