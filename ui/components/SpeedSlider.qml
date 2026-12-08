pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import GameTreeVisualizer
import "../theme"

Rectangle {
    id: root

    property int delayMs: 120
    property int minDelay: 0
    property int maxDelay: 1000

    signal delayChanged(int newDelayMs)

    color: "transparent"
    implicitWidth: 260
    implicitHeight: 36

    RowLayout {
        anchors.fill: parent
        spacing: 10

        StyledText {
            text: "Delay:"
            color: Theme.textSub
        }

        Slider {
            id: control
            Layout.fillWidth: true
            from: root.minDelay
            to: root.maxDelay
            value: root.delayMs
            stepSize: 5

            onMoved: {
                root.delayChanged(Math.round(control.value));
            }

            background: Rectangle {
                x: control.leftPadding
                y: control.topPadding + control.availableHeight / 2 - height / 2
                implicitWidth: 160
                implicitHeight: 4
                width: control.availableWidth
                height: implicitHeight
                radius: 2
                color: Theme.surface1

                Rectangle {
                    width: control.visualPosition * parent.width
                    height: parent.height
                    color: Theme.accent
                    radius: 2
                }
            }

            handle: Rectangle {
                x: control.leftPadding + control.visualPosition * (control.availableWidth - width)
                y: control.topPadding + control.availableHeight / 2 - height / 2
                implicitWidth: 18
                implicitHeight: 18
                radius: 9
                color: control.pressed ? Theme.surface2 : Theme.textMain
                border.color: Theme.accent
                border.width: 2
            }
        }

        StyledText {
            Layout.preferredWidth: 52
            horizontalAlignment: Text.AlignRight
            text: Math.round(control.value) === 0 ? "0 ms" : Math.round(control.value) + " ms"
            color: Theme.textMain
        }
    }
}
