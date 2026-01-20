import QtQuick 2.15
import QtQuick.Controls 2.15

RadioButton {
    id: control

    indicator: Rectangle {
        implicitWidth: 26
        implicitHeight: 26
        x: control.leftPadding
        y: parent.height / 2 - height / 2
        radius: 13
        border.color: rootWindow.bscBlue

        Rectangle {
            width: 14
            height: 14
            x: 6
            y: 6
            radius: 7
            color: rootWindow.bscBlue
            visible: control.checked
        }
    }

    contentItem: Text {
        text: control.text
        font: control.font
        opacity: enabled ? 1.0 : 0.3
        color: "black"
        verticalAlignment: Text.AlignVCenter
        leftPadding: control.indicator.width + control.spacing
    }
}
