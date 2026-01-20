import QtQuick 2.15
import QtQuick.Controls 2.15

TabButton {
    id: control

    font.pixelSize: rootWindow.screenFactor * 0.2

     contentItem: Text {
         text: control.text
         font: control.font
         opacity: enabled ? 1.0 : 0.3
         color: "black"
         horizontalAlignment: Text.AlignHCenter
         verticalAlignment: Text.AlignVCenter
         elide: Text.ElideRight
     }

     background: Rectangle {
         implicitWidth: 100
         implicitHeight: 40
         opacity: enabled ? 1 : 0.3
         border.color: control.checked ? rootWindow.bscBlue : "white"
         border.width: 2
     }
}
