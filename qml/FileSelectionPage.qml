import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import FileParse.Modules 1.0

Page {
    id: rootPage
    readonly property int titlePointSize: 36
    readonly property int subTitlePointSize: 24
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
                Label {
                    id: titleLabel

                    Layout.columnSpan: 4
                    text: "Options"
                    font.pointSize: rootPage.titlePointSize
                    color: rootWindow.bscBlue
                }

                Label {
                    id: delimiterOptionTitle
                    Layout.columnSpan: 2
                    Layout.fillWidth: true
                    Layout.preferredHeight: rootWindow.screenFactor * 0.5

                    text: "Input File Delimiter Type"

                    font.pointSize: rootPage.subTitlePointSize
                    fontSizeMode: Text.VerticalFit
                    verticalAlignment: Text.AlignVCenter

                    color: rootWindow.bscComplimentColor
                    // opacity: 0.8
                }

                BSCComboBox {
                    Layout.columnSpan: 2
                    Layout.fillWidth: true
                    Layout.preferredWidth: rootWindow.screenFactor * 5
                    Layout.preferredHeight: rootWindow.screenFactor * 0.5

                    font.pointSize: 18

                    model: [
                        "Tab Delimited",
                        "Semicolon Delimited",
                        "Comma Delimited",
                        "Space Delimited"
                    ]

                    Component.onCompleted: {
                        setDelimiter();
                    }

                    onCurrentIndexChanged: {
                        setDelimiter();
                    }

                    function setDelimiter()
                    {
                        if (currentIndex === 0)
                        {
                            fileParser.delimiter = "\t";
                        }
                        else if (currentIndex === 1)
                        {
                            fileParser.delimiter = ';';
                        }
                        else if (currentIndex === 2)
                        {
                            fileParser.delimiter = ',';
                        }
                        else if (currentIndex === 3)
                        {
                            fileParser.delimiter = ' ';
                        }
                    }
                }

                Label {
                    id: xeroOutputTitle
                    Layout.columnSpan: 2
                    Layout.fillWidth: true
                    Layout.topMargin: rootWindow.screenFactor * 0.1
                    Layout.preferredHeight: rootWindow.screenFactor * 0.5

                    text: "Generate Xero Formatted Output"

                    font.pointSize: rootPage.subTitlePointSize
                    fontSizeMode: Text.VerticalFit
                    verticalAlignment: Text.AlignVCenter

                    color: rootWindow.bscComplimentColor
                    // opacity: 0.8
                }

                Switch
                {
                    id: xeroOutSwitch
                    Layout.columnSpan: 2
                    Layout.fillWidth: true
                    Layout.topMargin: rootWindow.screenFactor * 0.1
                    Layout.preferredHeight: rootWindow.screenFactor * 0.5

                    checked: true

                    indicator: Rectangle {
                        id: indicatorRect
                         implicitWidth: 48
                         implicitHeight: 26
                         x: parent.width - indicatorRect.width
                         y: parent.height / 2 - height / 2
                         radius: 13
                         color: xeroOutSwitch.checked ? rootWindow.bscBlue : "#ffffff"
                         border.color: xeroOutSwitch.checked ? rootWindow.bscBlue : "#cccccc"

                         Rectangle {
                             x: xeroOutSwitch.checked ? parent.width - width : 0
                             width: 26
                             height: 26
                             radius: 13
                             color: xeroOutSwitch.down ? "#cccccc" : "#ffffff"
                             border.color: xeroOutSwitch.checked ? (rootWindow.bscBlue) : "#999999"
                         }
                    }
                }

                Label {
                    id: noteText
                    Layout.fillWidth: true
                    Layout.preferredHeight: rootWindow.screenFactor * 0.2
                    Layout.columnSpan: 4
                    Layout.topMargin: 0

                    text: "The Xero output will be generated in a directory alongside the output file."

                    font.pixelSize: rootWindow.screenFactor * 0.15
                    color: "grey"
                }

                Label {
                    id: recordsPerXeroLabel
                    Layout.columnSpan: 2
                    Layout.fillWidth: true
                    Layout.preferredHeight: rootWindow.screenFactor * 0.5

                    text: "Records per Xero File"

                    font.pointSize: rootPage.subTitlePointSize
                    fontSizeMode: Text.VerticalFit

                    verticalAlignment: Text.AlignVCenter

                    color: rootWindow.bscComplimentColor
                }

                TextField {
                    id: recordTextField
                    Layout.columnSpan: 2
                    Layout.fillWidth: true
                    Layout.preferredHeight: rootWindow.screenFactor * 0.5

                    validator: IntValidator {
                        bottom: 1
                        top: 100000000
                    }

                    onAcceptableInputChanged: {
                        color = acceptableInput ? "black" : "red"
                    }

                    font.pointSize: 18

                    text: "500"
                    selectByMouse: true
                    enabled: xeroOutSwitch.checked
                }
                Label {
                    id: errorText
                    Layout.fillWidth: true
                    Layout.preferredHeight: rootWindow.screenFactor * 0.2
                    Layout.columnSpan: 4
                    Layout.topMargin: 0

                    visible: !recordTextField.acceptableInput
                    text: "The record count must be between 1 - 100000000"

                    font.pixelSize: rootWindow.screenFactor * 0.15
                    font.bold: true
                    color: "red"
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
            titlePointSize: rootPage.titlePointSize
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
            titlePointSize: rootPage.titlePointSize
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
                text: "Start"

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

        generateXeroOutput: xeroOutSwitch.checked
        recordsPerXeroFile: {
            if (recordTextField.acceptableInput)
                return recordTextField.text;
            return 500;
        }
    }
}
