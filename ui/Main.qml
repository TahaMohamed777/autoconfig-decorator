import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import AutoConfigUi

ApplicationWindow {
    id: window
    required property var controller
    property string category: "Exterior"
    readonly property bool wide: width >= 960
    readonly property bool summaryVisible: category === "Order Summary"
    readonly property string displayedTotal: totalLabel.text
    width: 1330
    height: 840
    minimumWidth: 760
    minimumHeight: 580
    visible: true
    title: qsTr("AutoConfig")
    color: Theme.canvas
    font.family: Theme.family

    header: Rectangle {
        color: "#17191f"
        implicitHeight: headerRows.implicitHeight + 22
        ColumnLayout {
            id: headerRows
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.leftMargin: 23
            anchors.rightMargin: 23
            spacing: 9

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Image {
                    source: "qrc:/autoconfig/assets/icons/logo.svg"
                    Layout.preferredWidth: 29
                    Layout.preferredHeight: 29
                }
                Label {
                    text: qsTr("AutoConfig")
                    color: Theme.ink
                    font.pixelSize: 24
                    font.weight: Font.DemiBold
                }
                Item { Layout.fillWidth: true }
                ActionButton { text: qsTr("Load configuration"); onClicked: openFile.open() }
                ActionButton { text: qsTr("Design Pattern Inspector"); onClicked: inspector.open() }
            }
            RowLayout {
                Layout.fillWidth: true
                spacing: 7
                Repeater {
                    model: window.controller.carModels
                    ActionButton {
                        required property var modelData
                        Layout.fillWidth: !window.wide
                        text: modelData.name
                        active: window.controller.car.id === modelData.id
                        onClicked: window.controller.selectModel(modelData.id)
                    }
                }
                Item { Layout.fillWidth: window.wide }
                Repeater {
                    model: window.wide ? ["Exterior", "Interior", "Technology", "Performance", "Order Summary"] : []
                    ActionButton {
                        required property string modelData
                        text: modelData
                        active: window.category === modelData
                        onClicked: window.category = modelData
                    }
                }
            }
            RowLayout {
                visible: !window.wide
                Layout.fillWidth: true
                spacing: 7
                Repeater {
                    model: ["Exterior", "Interior", "Technology", "Performance", "Order Summary"]
                    ActionButton {
                        required property string modelData
                        Layout.fillWidth: true
                        text: modelData
                        active: window.category === modelData
                        onClicked: window.category = modelData
                    }
                }
            }
        }
    }

    ScrollView {
        id: workspace
        anchors.fill: parent
        anchors.margins: 22
        contentWidth: availableWidth
        clip: true
        GridLayout {
            width: workspace.availableWidth
            columns: window.wide ? 2 : 1
            columnSpacing: 16
            rowSpacing: 14
            Gallery {
                id: gallery
                controller: window.controller
                Layout.fillWidth: true
                Layout.preferredWidth: window.wide ? workspace.availableWidth * 0.62 : workspace.availableWidth
                Layout.preferredHeight: window.wide ? Math.max(510, workspace.availableHeight) : 500
                Layout.alignment: Qt.AlignTop
            }
            Rectangle {
                id: sidebar
                Layout.fillWidth: true
                Layout.preferredWidth: window.wide ? workspace.availableWidth * 0.34 : workspace.availableWidth
                Layout.preferredHeight: window.wide
                    ? Math.max(gallery.height, editor.implicitHeight + 34)
                    : editor.implicitHeight + 34
                Layout.alignment: Qt.AlignTop
                color: Theme.panel
                border.color: Theme.border
                radius: 12
                ColumnLayout {
                    id: editor
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 16
                    spacing: 14
                    FeaturePanel {
                        Layout.fillWidth: true
                        controller: window.controller
                        category: window.category
                        visible: !window.summaryVisible
                        onFeatureSelected: featureId => gallery.revealFeature(featureId)
                    }
                    PriceSummary {
                        Layout.fillWidth: true
                        controller: window.controller
                        visible: window.summaryVisible
                    }
                }
            }
        }
    }

    footer: Rectangle {
        color: "#181a20"
        implicitHeight: footerRows.implicitHeight + 22
        ColumnLayout {
            id: footerRows
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.leftMargin: 23
            anchors.rightMargin: 23
            spacing: 4
            Label {
                id: status
                Layout.fillWidth: true
                visible: false
                text: window.controller.message
                color: window.controller.messageIsError ? Theme.accent : Theme.ok
                wrapMode: Text.WordWrap
                font.pixelSize: 13
                Accessible.role: Accessible.AlertMessage
                Timer { id: statusTimer; interval: 6500; onTriggered: status.visible = false }
                Connections {
                    target: window.controller
                    function onMessageChanged() {
                        status.visible = true
                        statusTimer.restart()
                    }
                }
            }
            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                ColumnLayout {
                    spacing: 1
                    Label { text: qsTr("Vehicle total · USD"); font.pixelSize: 12; color: Theme.muted }
                    Label {
                        id: totalLabel
                        text: window.controller.formatPrice(window.controller.totalPrice)
                        color: Theme.ink
                        font.pixelSize: 28
                        font.weight: Font.DemiBold
                    }
                }
                Label {
                    text: qsTr("%1 selected").arg(window.controller.chain.length - 1)
                    color: Theme.muted
                    font.pixelSize: 13
                    Layout.leftMargin: 7
                }
                Item { Layout.fillWidth: true }
                ActionButton { text: qsTr("Reset configuration"); onClicked: resetDialog.open() }
                ActionButton { text: qsTr("Save configuration"); onClicked: saveFile.open() }
                ActionButton {
                    emphasis: true
                    text: qsTr("Confirm configuration")
                    onClicked: {
                        window.category = "Order Summary"
                        confirmation.open()
                    }
                }
            }
        }
    }

    FileDialog {
        id: openFile
        title: qsTr("Open an AutoConfig configuration")
        nameFilters: [qsTr("AutoConfig configuration (*.json)")]
        onAccepted: window.controller.load(selectedFile)
    }
    FileDialog {
        id: saveFile
        title: qsTr("Save your AutoConfig configuration")
        nameFilters: [qsTr("AutoConfig configuration (*.json)")]
        fileMode: FileDialog.SaveFile
        defaultSuffix: "json"
        onAccepted: window.controller.save(selectedFile)
    }
    Dialog {
        id: resetDialog
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 45, 430)
        title: qsTr("Reset configuration?")
        modal: true
        background: Rectangle { color: Theme.panel; border.color: Theme.border; radius: 10 }
        header: Label {
            text: resetDialog.title
            padding: 17
            color: Theme.ink
            font.pixelSize: 20
        }
        contentItem: Label {
            wrapMode: Text.WordWrap
            color: Theme.muted
            text: qsTr("Restore the Corvette with its studio paint, no added options, and cash payment.")
        }
        footer: Item {
            implicitHeight: 58
            RowLayout {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                anchors.rightMargin: 17
                ActionButton { text: qsTr("Cancel"); onClicked: resetDialog.reject() }
                ActionButton { text: qsTr("Reset"); emphasis: true; onClicked: resetDialog.accept() }
            }
        }
        onAccepted: {
            window.controller.reset()
            window.category = "Exterior"
            gallery.view = "front"
        }
    }
    Dialog {
        id: confirmation
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 45, 510)
        height: Math.min(window.height - 80, 580)
        title: qsTr("Configuration confirmed")
        modal: true
        padding: 17
        header: Label { text: confirmation.title; padding: 17; color: Theme.ink; font.pixelSize: 23 }
        background: Rectangle { color: Theme.panel; border.color: Theme.border; radius: 10 }
        footer: Item {
            implicitHeight: 56
            ActionButton {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                anchors.rightMargin: 17
                text: qsTr("Close")
                onClicked: confirmation.close()
            }
        }
        contentItem: ScrollView {
            id: confirmationScroll
            contentWidth: availableWidth
            clip: true
            ColumnLayout {
                width: confirmationScroll.availableWidth
                spacing: 11
                PriceSummary { Layout.fillWidth: true; controller: window.controller; compact: true }
                Label {
                    Layout.fillWidth: true
                    text: qsTr("Your configuration is ready to save. This is an illustrative quote.")
                    color: Theme.muted
                    wrapMode: Text.WordWrap
                }
                ActionButton { text: qsTr("Save configuration"); onClicked: saveFile.open() }
            }
        }
    }
    PatternInspector {
        id: inspector
        parent: Overlay.overlay
        controller: window.controller
        x: window.wide ? 24 : (window.width - width) / 2
        y: Math.max(4, (window.height - height) / 2)
        width: window.wide ? Math.min(710, window.width * 0.57) : window.width - 45
        height: Math.min(window.height - 80, 660)
    }
}
