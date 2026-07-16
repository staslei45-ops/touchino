import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: libTab
    property int progressDone: 0
    property int progressTotal: 0
    property string progressName: ""

    Connections {
        target: backend
        function onLibraryProgress(done, total, name) {
            libTab.progressDone = done
            libTab.progressTotal = total
            libTab.progressName = name
        }
        function onSearchResultsChanged() {
            searchResults.model = backend.searchResults
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        Label {
            text: "📚 Library Manager"
            font.pixelSize: 16
            font.bold: true
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 2
            columnSpacing: 6
            rowSpacing: 6

            TextField {
                id: searchField
                Layout.fillWidth: true
                placeholderText: "Search library..."
                implicitHeight: 40
            }
            Button {
                text: "🔍 Search"
                implicitHeight: 40
                onClicked: {
                    backend.searchLibrary(searchField.text)
                }
            }
        }

        ListView {
            id: searchResults
            Layout.fillWidth: true
            Layout.preferredHeight: 120
            model: []
            delegate: ItemDelegate {
                width: parent.width
                height: 40
                text: modelData
                font.pixelSize: 12
            }
            visible: model.length > 0
        }

        Button {
            text: backend.busy ? "Installing…" : "⬇ Install ALL Libraries"
            Layout.fillWidth: true
            implicitHeight: 56
            font.pixelSize: 14
            enabled: !backend.busy
            onClicked: backend.installAllLibraries()
        }

        ProgressBar {
            Layout.fillWidth: true
            from: 0
            to: Math.max(libTab.progressTotal, 1)
            value: libTab.progressDone
            visible: backend.busy
        }
        Label {
            visible: backend.busy
            text: libTab.progressName + " (" + libTab.progressDone + "/" + libTab.progressTotal + ")"
        }

        RowLayout {
            Layout.fillWidth: true
            TextField {
                id: singleLib
                Layout.fillWidth: true
                placeholderText: "Library name"
                implicitHeight: 40
            }
            Button {
                text: "Install"
                implicitHeight: 40
                onClicked: if (singleLib.text.length > 0) backend.installLibrary(singleLib.text)
            }
        }

        Label { text: "Installed libraries:"; font.bold: true }

        ListView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: backend.installedLibraries()
            delegate: ItemDelegate {
                width: parent.width
                height: 36
                text: modelData
                font.pixelSize: 12
            }
        }

        Button {
            text: "⟳ Refresh"
            Layout.fillWidth: true
            implicitHeight: 40
            onClicked: libTab.forceLayout()
        }
    }

    function forceLayout() {
        var l = backend.installedLibraries()
    }
}
