import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

Rectangle {
    id: gallery
    required property var controller
    property string view: "front"
    readonly property var angles: [
        { id: "front", label: "Front" }, { id: "side", label: "Side" },
        { id: "rear", label: "Rear" }, { id: "interior", label: "Interior" }
    ]
    readonly property string carId: String(controller.car.id)
    readonly property string imageUrl: "image://cars/" + gallery.carId + "/" + gallery.view
        + "/" + gallery.controller.paintId + "/" + gallery.controller.previewOptions

    function revealFeature(id) {
        if (["leather", "ambient", "gps", "audio"].includes(id)) {
            view = "interior"
        } else if (view === "interior") {
            view = id === "wheels" || id === "performance" ? "side" : "front"
        }
    }

    color: Theme.panel
    border.color: Theme.border
    radius: 12

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 13

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 3
                Label {
                    Layout.fillWidth: true
                    text: gallery.controller.car.name
                    font.family: Theme.family
                    font.pixelSize: gallery.width < 530 ? 28 : 35
                    font.weight: Font.DemiBold
                    color: Theme.ink
                    elide: Text.ElideRight
                }
                Label {
                    Layout.fillWidth: true
                    text: gallery.controller.car.description
                    color: Theme.muted
                    font.pixelSize: 13
                    wrapMode: Text.WordWrap
                }
            }
            Label {
                text: gallery.controller.formatPrice(gallery.controller.basePrice)
                color: Theme.ink
                font.pixelSize: 22
                font.weight: Font.DemiBold
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 195
            color: "#131419"
            radius: 7
            clip: true
            Image {
                id: photo
                anchors.fill: parent
                source: gallery.imageUrl
                fillMode: gallery.view === "interior" || width / Math.max(1, height) > 2.4
                    ? Image.PreserveAspectFit : Image.PreserveAspectCrop
                asynchronous: true
                opacity: status === Image.Ready ? 1 : 0
                Behavior on opacity { NumberAnimation { duration: 230; easing.type: Easing.OutCubic } }
            }
            Label {
                anchors.centerIn: parent
                visible: photo.status === Image.Error
                text: qsTr("Preview unavailable")
                color: Theme.muted
            }
            BusyIndicator {
                anchors.centerIn: parent
                running: photo.status === Image.Loading
                visible: running
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 5
            Repeater {
                model: gallery.angles
                ActionButton {
                    required property var modelData
                    Layout.fillWidth: true
                    leftPadding: 5
                    rightPadding: 5
                    text: modelData.label
                    active: gallery.view === modelData.id
                    onClicked: gallery.view = modelData.id
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 5
            Label {
                text: qsTr("Paint")
                color: Theme.muted
                font.pixelSize: 13
            }
            Repeater {
                model: gallery.controller.paintChoices
                Button {
                    id: swatchButton
                    required property var modelData
                    readonly property bool active: gallery.controller.paintId === modelData.id
                    implicitWidth: gallery.width < 510 ? 29 : 34
                    implicitHeight: implicitWidth
                    padding: 5
                    hoverEnabled: true
                    Accessible.name: modelData.name
                    Accessible.description: active ? qsTr("Selected") : ""
                    ToolTip.text: modelData.name
                    ToolTip.visible: hovered
                    onClicked: gallery.controller.selectPaint(modelData.id)
                    contentItem: Rectangle {
                        radius: width / 2
                        color: swatchButton.modelData.swatch
                        border.color: "#697580"
                    }
                    background: Rectangle {
                        radius: width / 2
                        color: swatchButton.hovered ? Theme.floating : "transparent"
                        border.color: swatchButton.active || swatchButton.visualFocus ? Theme.ink : "transparent"
                        border.width: 2
                    }
                }
            }
            Label {
                Layout.fillWidth: true
                text: {
                    const choices = gallery.controller.paintChoices
                    for (let index = 0; index < choices.length; ++index) {
                        if (choices[index].id === gallery.controller.paintId)
                            return choices[index].name
                    }
                    return ""
                }
                Accessible.name: gallery.view === "interior"
                    ? qsTr("%1, with coordinated cabin accents").arg(text) : text
                color: Theme.ink
                elide: Text.ElideRight
                font.pixelSize: 13
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 7
            Repeater {
                model: [
                    { label: "Layout", value: gallery.controller.car.layout },
                    { label: "Engine", value: gallery.controller.car.engine },
                    { label: "Drive", value: gallery.controller.car.drive }
                ]
                Rectangle {
                    id: spec
                    required property var modelData
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    implicitHeight: 52
                    border.color: Theme.border
                    color: "#181a20"
                    radius: 5
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 7
                        spacing: 1
                        Label {
                            text: spec.modelData.label
                            color: Theme.muted
                            font.pixelSize: 11
                        }
                        Label {
                            Layout.fillWidth: true
                            text: spec.modelData.value
                            color: Theme.ink
                            font.pixelSize: gallery.width < 480 ? 11 : 13
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                        }
                    }
                }
            }
        }
    }
}
