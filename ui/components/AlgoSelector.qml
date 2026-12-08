pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import GameTreeVisualizer
import "../theme"

ComboBox {
    id: root

    property color hoverColor: Theme.surface1
    property color pressedColor: Theme.surface2
    property color textColor: Theme.textMain
    property color backgroundColor: Theme.surface0
    property string label: "Algorithm"
    property int bWidth: 200
    property int bHeight: 42
    property int selectedAlgorithm: GameController.AlphaBeta

    signal algorithmSelected(int algorithm)

    textRole: "text"
    valueRole: "value"

    model: ListModel {
        ListElement {
            text: "Minimax"
            value: GameController.Minimax
        }
        ListElement {
            text: "Minimax (Alpha-Beta)"
            value: GameController.AlphaBeta
        }
        ListElement {
            text: "Monte Carlo (MCTS)"
            value: GameController.MCTS
        }
    }

    currentIndex: indexOfValue(selectedAlgorithm)

    onSelectedAlgorithmChanged: {
        const idx = indexOfValue(selectedAlgorithm);
        if (idx >= 0 && currentIndex !== idx) {
            currentIndex = idx;
        }
    }

    onActivated: {
        root.algorithmSelected(Number(root.currentValue));
    }

    delegate: ItemDelegate {
        id: delegate

        required property var model
        required property int index

        width: root.width
        contentItem: StyledText {
            text: delegate.model.text
            color: root.textColor
            verticalAlignment: Text.AlignVCenter
        }
        highlighted: root.highlightedIndex === index

        background: Rectangle {
            color: delegate.highlighted ? root.hoverColor : root.backgroundColor
            radius: 6
        }
    }

    contentItem: StyledText {
        leftPadding: 10
        rightPadding: root.indicator.width + root.spacing + 6
        text: root.currentIndex === -1 ? root.label : root.displayText
        color: root.pressed ? root.pressedColor : root.textColor
        verticalAlignment: Text.AlignVCenter
    }

    indicator: Canvas {
        id: canvas
        x: root.width - width - root.rightPadding - 8
        y: root.topPadding + (root.availableHeight - height) / 2
        width: 12
        height: 8
        contextType: "2d"

        Connections {
            target: root
            function onPressedChanged() {
                canvas.requestPaint();
            }
        }

        onPaint: {
            context.reset();
            context.moveTo(0, 0);
            context.lineTo(width, 0);
            context.lineTo(width / 2, height);
            context.closePath();
            context.fillStyle = root.pressed ? root.hoverColor : root.textColor;
            context.fill();
        }
    }

    popup: Popup {
        y: root.height + 4
        width: root.width
        height: Math.min(contentItem.implicitHeight, root.Window.height - topMargin - bottomMargin)

        contentItem: ListView {
            clip: true
            implicitHeight: contentHeight
            model: root.popup.visible ? root.delegateModel : null
            currentIndex: root.highlightedIndex
        }

        background: Rectangle {
            radius: 8
            color: root.backgroundColor
            border.color: root.hoverColor
            border.width: 1
        }
    }

    background: Rectangle {
        implicitHeight: root.bHeight
        implicitWidth: root.bWidth
        radius: 6
        color: root.hovered ? root.hoverColor : root.backgroundColor
    }
}
