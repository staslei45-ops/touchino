import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    visible: true
    width: 480
    height: 854
    title: "Touchino"

    property string sketchDir: "/home/pu/sketches"
    property string fqbn: "arduino:avr:uno"
    property string selectedPort: backend.ports.length > 0 ? backend.ports[0] : ""

    header: ToolBar {
        height: 56
        RowLayout {
            anchors.fill: parent
            anchors.margins: 6
            Label {
                text: "Touchino"
                font.pixelSize: 20
                font.bold: true
                Layout.fillWidth: true
            }
            BusyIndicator {
                running: backend.busy
                visible: backend.busy
                width: 32; height: 32
            }
        }
    }

    SwipeView {
        id: swipeView
        anchors.fill: parent
        anchors.bottomMargin: tabBar.height
        currentIndex: tabBar.currentIndex

        CodeEditor { id: codeEditor }
        LibraryManager { id: libraryManager }
        SerialMonitor { id: serialMonitor }
    }

    footer: TabBar {
        id: tabBar
        currentIndex: swipeView.currentIndex
        TabButton { text: "Sketch"; font.pixelSize: 16; implicitHeight: 64 }
        TabButton { text: "Libraries"; font.pixelSize: 16; implicitHeight: 64 }
        TabButton { text: "Monitor"; font.pixelSize: 16; implicitHeight: 64 }
    }
}
