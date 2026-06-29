import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    id: rootWindow
    height: 750
    width: 900

    visible: true

    readonly property double screenFactor: Screen.pixelDensity * 25.4
    readonly property string bscBlue: "#1639c6"
    readonly property string bscComplimentColor: "#91C616"
    readonly property string bscSecondaryColor: "#C64B16"

    header: TabBar {
        id: tabBarObject
        height: rootWindow.screenFactor * 0.4
        width: parent.width

        BSCTabButton {
            text: "File Conversion"
        }

        BSCTabButton {
            text: "Log Output"
        }
    }

    StackLayout {
        anchors.fill: parent
        currentIndex: tabBarObject.currentIndex

        FileSelectionPage {
            Layout.fillHeight: true
            Layout.fillWidth: true
        }

        LogOutputPage {
            Layout.fillHeight: true
            Layout.fillWidth: true
        }
    }
}
