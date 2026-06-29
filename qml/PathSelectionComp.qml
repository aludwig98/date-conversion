import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import FileParse.Modules 1.0
import QtQuick.Dialogs 1.3

Pane {
    id: rootPane
    required property string title
    required property int titlePointSize
    required property bool fileMustExist
    property alias selectionText: inputTextField.text
    property bool hasError: warningLabel.text !== ""

    signal clicked();

    FileDialog {
        id: fileBrowserDialog

        title: "Select file"
        selectExisting: rootPane.fileMustExist

        onAccepted:
        {
            // if (selectFolderSwitch.checked)
            // {
            //     // Set from the accetped folder
            //     rootPane.selectionText = fileUrlToString(fileBrowserDialog.folder);
            // }
            // else
            {
                // Set from the accetped file
                rootPane.selectionText = fileUrlToString(fileBrowserDialog.fileUrl);
            }
        }
    }

    function fileUrlToString(inputUrl)
    {
        var pathString = inputUrl.toString();
        pathString = pathString.replace(/^(file:\/{3})|(qrc:\/{2})|(http:\/{2})/,"");
        // unescape html codes like '%23' for '#'
        return decodeURIComponent(pathString);
    }

    ColumnLayout {
        anchors.fill: parent

        Label {
            id: inputPathLabel
            Layout.fillWidth: true
            Layout.preferredHeight: rootWindow.screenFactor * 0.5

            font.pointSize: rootPane.titlePointSize
            fontSizeMode: Text.VerticalFit
            text: rootPane.title

            color: rootWindow.bscBlue
        }
        RowLayout {
            id: inputRowArea
            Layout.fillWidth: true
            Layout.preferredHeight: rootWindow.screenFactor * 0.5
            TextField {
                id: inputTextField
                Layout.fillWidth: true
                Layout.preferredHeight: rootWindow.screenFactor * 0.5

                font.pixelSize: rootWindow.screenFactor * 0.2
                topPadding: rootWindow.screenFactor * 0.1
                bottomPadding: rootWindow.screenFactor * 0.1

                selectByMouse: true

                onTextChanged: {
                    if (!fileMustExist)
                    {
                        return;
                    }
                    else if (!fileParser.fileExists(inputTextField.text))
                    {
                        warningLabel.text = "The selected file does not exist!";
                    }
                    else
                    {
                        warningLabel.text = "";
                    }
                }
                FileParser {
                    id: fileParser
                }
            }
            Button {
                id: browseInput

                Layout.preferredWidth: implicitWidth
                Layout.preferredHeight: rootWindow.screenFactor * 0.5

                font.pixelSize: rootWindow.screenFactor * 0.2

                text: "Browse"
                onClicked: {
                    fileBrowserDialog.open();
                }

                background: Rectangle {
                     implicitWidth: 100
                     implicitHeight: 40
                     opacity: enabled ? 1 : 0.3
                     color: rootWindow.bscBlue
                     radius: 4
                 }
                contentItem: Text {
                    text: browseInput.text
                    font: browseInput.font
                    opacity: browseInput.enabled ? 1.0 : 0.5
                    color: "white"
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }
        }
        Label {
            id: warningLabel


        }
    }
}
