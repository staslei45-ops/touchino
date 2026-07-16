import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: editorTab
    property string currentFile: ""
    
    Component.onCompleted: {
        backend.ensureSketchDir(root.sketchDir)
        loadInoFile()
    }
    
    function loadInoFile() {
        var folderName = root.sketchDir.substring(root.sketchDir.lastIndexOf('/') + 1)
        var inoPath = root.sketchDir + "/" + folderName + ".ino"
        var loaded = backend.loadSketch(inoPath)
        if (loaded !== "") {
            editor.text = loaded
            currentFile = folderName + ".ino"
        } else {
            backend.createInoFile(root.sketchDir)
            var newLoaded = backend.loadSketch(inoPath)
            if (newLoaded !== "") {
                editor.text = newLoaded
                currentFile = folderName + ".ino"
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 4

        RowLayout {
            Layout.fillWidth: true
            Layout.margins: 6
            Label { 
                text: "📁 " + currentFile
                font.pixelSize: 12
                color: "#4fc3f7"
                Layout.fillWidth: true
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: parent.height * 0.40

            TextArea {
                id: editor
                font.family: "monospace"
                font.pixelSize: 15
                wrapMode: TextArea.NoWrap
                selectByMouse: true
                background: Rectangle { color: "#1e1e1e" }
                color: "#d4d4d4"
            }
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 4
            columnSpacing: 4
            rowSpacing: 4
            Layout.margins: 6

            Button {
                text: "📄 .ino"
                Layout.fillWidth: true
                implicitHeight: 40
                onClicked: {
                    backend.createInoFile(root.sketchDir)
                    loadInoFile()
                }
            }
            Button {
                text: "📄 .h"
                Layout.fillWidth: true
                implicitHeight: 40
                onClicked: {
                    backend.createHFile(root.sketchDir)
                }
            }
            Button {
                text: "📄 .cpp"
                Layout.fillWidth: true
                implicitHeight: 40
                onClicked: {
                    backend.createCppFile(root.sketchDir)
                }
            }
            Button {
                text: "💾 Save"
                Layout.fillWidth: true
                implicitHeight: 40
                onClicked: {
                    var folderName = root.sketchDir.substring(root.sketchDir.lastIndexOf('/') + 1)
                    var path = root.sketchDir + "/" + folderName + ".ino"
                    backend.saveSketch(path, editor.text)
                }
            }
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 3
            columnSpacing: 4
            rowSpacing: 4
            Layout.margins: 6

            Button {
                text: "📁 New Project"
                Layout.fillWidth: true
                implicitHeight: 40
                onClicked: {
                    var dir = "/home/pu/" + projectName.text
                    backend.createNewProject(dir)
                    root.sketchDir = dir
                    loadInoFile()
                }
            }
            TextField {
                id: projectName
                Layout.fillWidth: true
                placeholderText: "project_name"
                implicitHeight: 40
            }
            Button {
                text: "📂 Open"
                Layout.fillWidth: true
                implicitHeight: 40
                onClicked: {
                    var dir = "/home/pu/" + projectName.text
                    backend.openProject(dir)
                    root.sketchDir = dir
                    loadInoFile()
                }
            }
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 3
            columnSpacing: 4
            rowSpacing: 4
            Layout.margins: 6

            Button {
                text: "⟳ Ports"
                Layout.fillWidth: true
                implicitHeight: 40
                onClicked: backend.refreshPorts()
            }
            Button {
                text: "▶ Compile"
                Layout.fillWidth: true
                implicitHeight: 40
                enabled: !backend.busy
                onClicked: {
                    var folderName = root.sketchDir.substring(root.sketchDir.lastIndexOf('/') + 1)
                    var path = root.sketchDir + "/" + folderName + ".ino"
                    backend.saveSketch(path, editor.text)
                    backend.compile(root.sketchDir, root.fqbn)
                }
            }
            Button {
                text: "⬆ Upload"
                Layout.fillWidth: true
                implicitHeight: 40
                enabled: !backend.busy && root.selectedPort !== ""
                onClicked: {
                    var folderName = root.sketchDir.substring(root.sketchDir.lastIndexOf('/') + 1)
                    var path = root.sketchDir + "/" + folderName + ".ino"
                    backend.saveSketch(path, editor.text)
                    backend.upload(root.sketchDir, root.fqbn, root.selectedPort)
                }
            }
            Button {
                text: "📦 Export Bin"
                Layout.fillWidth: true
                implicitHeight: 40
                enabled: !backend.busy
                onClicked: {
                    backend.exportBinary(root.sketchDir)
                }
            }
            Button {
                text: "🔍 Search Lib"
                Layout.fillWidth: true
                implicitHeight: 40
                onClicked: {
                    backend.searchLibrary(searchLib.text)
                }
            }
            TextField {
                id: searchLib
                Layout.fillWidth: true
                placeholderText: "library name"
                implicitHeight: 40
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.margins: 6
            Label { text: "Board:" }
            ComboBox {
                Layout.fillWidth: true
                model: ["arduino:avr:uno", "arduino:avr:nano", "arduino:avr:mega", "esp32:esp32:esp32"]
                onCurrentTextChanged: root.fqbn = currentText
            }
        }
        RowLayout {
            Layout.fillWidth: true
            Layout.margins: 6
            Label { text: "Port:" }
            ComboBox {
                Layout.fillWidth: true
                model: backend.ports
                onCurrentTextChanged: root.selectedPort = currentText
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            TextArea {
                readOnly: true
                text: backend.output
                font.family: "monospace"
                font.pixelSize: 12
                wrapMode: TextArea.Wrap
                background: Rectangle { color: "#0c0c0c" }
                color: "#7fffb0"
                onTextChanged: cursorPosition = length
            }
        }
    }
}
