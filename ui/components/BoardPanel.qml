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

        AlgoSelector {
            Layout.fillWidth: true
            Layout.preferredHeight: 42
            enabled: !root.controller.isThinking
            selectedAlgorithm: root.controller.algorithmType
            onAlgorithmSelected: algo => {
                root.controller.algorithmType = algo;
            }
        }

        SpeedSlider {
            delayMs: controller.stepDelayMs
            onDelayChanged: ms => {
                controller.stepDelayMs = ms;
            }
        }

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
