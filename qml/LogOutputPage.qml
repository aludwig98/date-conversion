import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Dialogs 1.3

Page {
    FileDialog {
        id: saveFileBrowser

        title: "Select file to save logs to"

        selectExisting: false
        onAccepted: {
            saveLogs(saveFileBrowser.fileUrl);
        }
    }

Flickable {
    id: logFlick
            anchors.fill: parent
            contentHeight: logLabel.paintedHeight
            contentWidth: width
    Label {
        id: logLabel

        width: parent.width - sb.width

        wrapMode: Text.WordWrap

        text: logMessages
    }

    ScrollBar.vertical: ScrollBar {
        id: sb
        parent: logFlick

        anchors.right: parent.TopRight
        anchors.top: parent.top
        anchors.bottom: parent.bottom
    }
}
    footer: Rectangle {
        width: parent.width
        height: rootWindow.screenFactor * 0.5

        color: rootWindow.bscBlue

        RowLayout {
            anchors.fill: parent

                    Button {
                        id: clearLogsBtn
                        text: "Clear Logs"

                        Layout.fillHeight: true
                        Layout.preferredWidth: implicitWidth

                        font.pixelSize: rootWindow.screenFactor * 0.2

                        onClicked: {
                                    clearLogs();
                        }

                        background: Item{}
                        contentItem: Text {
                            text: clearLogsBtn.text
                            font: clearLogsBtn.font
                            opacity: clearLogsBtn.enabled ? 1.0 : 0.5
                            color: "white"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    Button {
                        id: saveLogsBtn
                        text: "Save Logs"

                        Layout.fillHeight: true
                        Layout.preferredWidth: implicitWidth

                        font.pixelSize: rootWindow.screenFactor * 0.2

                        onClicked: {
                            saveFileBrowser.open();
                        }

                        background: Item{}
                        contentItem: Text {
                            text: saveLogsBtn.text
                            font: saveLogsBtn.font
                            opacity: saveLogsBtn.enabled ? 1.0 : 0.5
                            color: "white"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }
        }
    }
}
