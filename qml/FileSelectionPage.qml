import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import FileParse.Modules 1.0

Page {
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: rootWindow.screenFactor * 0.1

        // ====================================================================
        // Delimiter selection for the input file
        // ====================================================================
        Frame {
            Layout.fillWidth: true
            Layout.preferredHeight: implicitHeight
            GridLayout {
                anchors.fill: parent
                columns: 4
                rows: 2
                Label {
                    id: titleLabel
                    Layout.columnSpan: 4
                    Layout.fillWidth: true
                    Layout.preferredHeight: rootWindow.screenFactor * 0.3

                    text: "Input File Delimiter Type"

                    font.pointSize: 36
                    fontSizeMode: Text.VerticalFit

                    color: rootWindow.bscBlue
                }

                BSCRadioButton {
                    id: tabDelimited

                    Layout.fillHeight: true
                    Layout.fillWidth: true

                    font.pixelSize: rootWindow.screenFactor * 0.15
                    text: "Tab Delimited"
                    checked: true
                    Component.onCompleted: {
                        fileParser.delimiter = "\t";
                    }

                    onCheckedChanged: {
                        fileParser.delimiter = "\t";
                    }
                }
                BSCRadioButton {
                    id: semiColonDelimited

                    Layout.fillHeight: true
                    Layout.fillWidth: true

                    font.pixelSize: rootWindow.screenFactor * 0.15
                    text: "Semicolon Delimited"

                    onCheckedChanged: {
                        fileParser.delimiter = ';';
                    }
                }
                BSCRadioButton {
                    id: commaDelimited

                    Layout.fillHeight: true
                    Layout.fillWidth: true

                    font.pixelSize: rootWindow.screenFactor * 0.15
                    text: "Comma Delimited"

                    onCheckedChanged: {
                        fileParser.delimiter = ',';
                    }
                }
                BSCRadioButton {
                    id: spaceDelimited

                    Layout.fillHeight: true
                    Layout.fillWidth: true

                    font.pixelSize: rootWindow.screenFactor * 0.15
                    text: "Space Delimited"

                    onCheckedChanged: {
                        fileParser.delimiter = ' ';
                    }
                }
            }
        }

        // ====================================================================
        // Input Path Definition
        // ====================================================================
        PathSelectionComp {
            id: inputPathSel
            Layout.fillWidth: true
            Layout.preferredHeight: implicitHeight

            title: "Input File"
            fileMustExist: true
        }


        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: rootWindow.screenFactor * 0.25
            Layout.alignment: Qt.AlignVCenter | Qt.AlignLeft
            visible: false
            Switch {
                id: selectFolderSwitch
                Layout.fillHeight: true
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignVCenter | Qt.AlignLeft
            }
            Label {
                id: folderOrFileLabel
                Layout.fillWidth: true
                Layout.preferredHeight: rootWindow.screenFactor * 0.25
                Layout.alignment: Qt.AlignVCenter | Qt.AlignLeft

                font.pointSize: 36
                fontSizeMode: Text.VerticalFit
                text: "Select Folder"
            }
        }

        // ====================================================================
        // Output Path Definition
        // ====================================================================
        PathSelectionComp {
            id: outputPathSel
            Layout.fillWidth: true
            Layout.preferredHeight: implicitHeight

            title: "Output File"
            fileMustExist: false
        }
        Item {
            Layout.fillHeight: true
        }
    }

    footer: Rectangle {
        width: parent.width
        height: rootWindow.screenFactor * 0.5

        color: rootWindow.bscBlue
        RowLayout {
            anchors.fill: parent
            anchors.margins: rootWindow.screenFactor * 0.1

            Button {
                id: startConvertBtn
                text: "Convert Dates"

                Layout.fillHeight: true
                Layout.preferredWidth: implicitWidth

                font.pixelSize: rootWindow.screenFactor * 0.2

                enabled: {
                    if (fileParser.busy)
                    {
                        return false;
                    }
                    else
                    {
                        return inputPathSel.selectionText !== "" && outputPathSel.selectionText !== "" && !inputPathSel.hasError && !outputPathSel.hasError;
                    }
                }

                onClicked: {
                    // Clear the previous run's logs.
                    clearLogs();
                    statusLoader.sourceComponent = fileProgressComp
                    fileParser.reset();
                    fileParser.parseFiles(inputPathSel.selectionText, outputPathSel.selectionText);
                }

                background: Rectangle {
                     implicitWidth: 100
                     implicitHeight: 40
                     opacity: enabled ? 1 : 0.3
                     color: "#14eb42"
                     radius: 4
                 }
                contentItem: Text {
                    text: startConvertBtn.text
                    font: startConvertBtn.font
                    opacity: startConvertBtn.enabled ? 1.0 : 0.5
                    color: "black"
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }
            Loader {
                id: statusLoader
                Layout.fillHeight: true
                Layout.fillWidth: true

                sourceComponent: statusLabelComp
            }
            Component {
                id: statusLabelComp
                Label {
                    id: statusLabel

                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter

                    color: "white"
                    font.bold: true
                    elide: Text.ElideMiddle

                    font.pointSize: 38
                    fontSizeMode: Text.Fit

                    text: {
                        var toolTipText = "";
                        if (!startConvertBtn.enabled)
                        {
                            if (inputPathSel.selectionText === "")
                            {
                                toolTipText += "An input path/file must be defined. ";
                            }
                            if (outputPathSel.selectionText === "")
                            {
                                toolTipText += "An output path/file must be defined. ";
                            }
                        }
                        else
                        {
                            toolTipText = "Ready to convert the dates in the input file."
                        }
                        return toolTipText;
                    }
                }
            }

            Component {
                id: fileProgressComp
                ProgressBar {
                    id: fileProgress

                    from: 0
                    to: 100

                    value: fileParser.percentComplete

                    background: Rectangle {
                         implicitWidth: 200
                         implicitHeight: 6
                         color: "#e6e6e6"
                         radius: 3
                     }

                     contentItem: Item {
                         implicitWidth: 200
                         implicitHeight: 4

                         // Progress indicator for determinate state.
                         Rectangle {
                             width: fileProgress.visualPosition * parent.width
                             height: parent.height
                             radius: 2
                             color: "#14eb42"
                             visible: !fileProgress.indeterminate
                         }

                         Label {
                             anchors.centerIn: parent

                             color: "black"

                             font.pixelSize: rootWindow.screenFactor * 0.2
                             fontSizeMode: Text.VerticalFit

                             text: fileParser.percentComplete + "%"
                         }

                         // Scrolling animation for indeterminate state.
                         Item {
                             anchors.fill: parent
                             visible: fileProgress.indeterminate
                             clip: true

                             Row {
                                 spacing: 20

                                 Repeater {
                                     model: fileProgress.width / 40 + 1

                                     Rectangle {
                                         color: "grey"
                                         width: 20
                                         height: fileProgress.height
                                     }
                                 }
                                 XAnimator on x {
                                     from: 0
                                     to: -40
                                     loops: Animation.Infinite
                                     running: fileProgress.indeterminate
                                 }
                             }
                         }
                     }

                }
            }
        }
    }

    FileParser {
        id: fileParser
    }
}
