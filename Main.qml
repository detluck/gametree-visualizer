import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "ui/components"
import "ui/theme"
import GameTreeVisualizer

Window {
    id: root
    visible: true
    width: 1200
    height: 800
    color: Theme.bgGrid

    GameController {
        id: controller
    }

    Behavior on color {
        ColorAnimation {
            duration: 150
        }
    }
}
