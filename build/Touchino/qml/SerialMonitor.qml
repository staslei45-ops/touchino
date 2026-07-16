import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 8

        Label {
            text: "📡 Serial Monitor"
            font.pixelSize: 16
            font.bold: true
        }

        Label {
            text: "Uses: arduino-cli monitor -p PORT"
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
            color: "gray"
        }

        RowLayout {
            Layout.fillWidth: true
            Label { text: "Port:" }
            ComboBox {
                Layout.fillWidth: true
                model: backend.ports
            }
            Button {
                text: "⟳"
                implicitWidth: 48
                onClicked: backend.refreshPorts()
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            TextArea {
                readOnly: true
                text: backend.output
                font.family: "monospace"
                font.pixelSize: 13
                wrapMode: TextArea.Wrap
                background: Rectangle { color: "#0c0c0c" }
                color: "#7fd0ff"
            }
        }
    }
}
