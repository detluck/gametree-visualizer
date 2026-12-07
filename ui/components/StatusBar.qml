pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import GameTreeVisualizer
import "../theme"

Rectangle {
    id: root

    required property GameController controller

    height: 32
    color: Theme.bgBase

    RowLayout {
        spacing: 8
        anchors.fill: parent
        anchors.leftMargin: 12
        anchors.rightMargin: 12
        anchors.verticalCenter: parent.verticalCenter

        Toaster {
            id: toaster

            Layout.fillWidth: true
            Layout.preferredHeight: 24
            Layout.alignment: Qt.AlignVCenter
        }

        StyledText {
            Layout.fillHeight: true
            font.pixelSize: 13
            text: Theme.isDark ? "Dark mode" : "Light mode"
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: Theme.toggleTheme()
            }
        }

        StyledIcon {
            Layout.preferredHeight: 20
            Layout.preferredWidth: 20
            imageSource: Theme.isDark ? "../assets/svgs/dark.svg" : "../assets/svgs/light.svg"
            imageColor: Theme.bgBaseReverse

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: Theme.toggleTheme()
            }
        }
    }

    Connections {
        target: root.controller

        function onToast(message, level) {
            toaster.showMessage(message, level);
        }
    }
}
