import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ColumnLayout {
    id: summary
    required property var controller
    property bool compact: false
    spacing: 10

    Label {
        Layout.fillWidth: true
        text: summary.compact ? summary.controller.car.name : qsTr("Order summary")
        font.pixelSize: 25
        font.weight: Font.DemiBold
        color: Theme.ink
        wrapMode: Text.WordWrap
    }
    Label {
        Layout.fillWidth: true
        visible: !summary.compact
        text: summary.controller.car.name
        color: Theme.muted
        font.pixelSize: 15
        wrapMode: Text.WordWrap
    }
    Rectangle { Layout.fillWidth: true; implicitHeight: 1; color: Theme.border }
    Repeater {
        model: [{ label: "Base price", price: summary.controller.basePrice, prefix: "" }]
            .concat(Array.from(summary.controller.chain).slice(1).map(step => ({ label: step.label, price: step.addedCost, prefix: "+" })))
            .concat([{ label: "Customization", price: summary.controller.optionsPrice, prefix: "+" }])
        RowLayout {
            required property var modelData
            Layout.fillWidth: true
            spacing: 12
            Label {
                Layout.fillWidth: true
                text: parent.modelData.label
                color: Theme.muted
                font.pixelSize: 14
                wrapMode: Text.WordWrap
            }
            Label {
                text: parent.modelData.prefix + summary.controller.formatPrice(parent.modelData.price)
                color: Theme.ink
                font.pixelSize: 14
            }
        }
    }
    Rectangle { Layout.fillWidth: true; implicitHeight: 1; color: Theme.border }
    RowLayout {
        Layout.fillWidth: true
        Label {
            Layout.fillWidth: true
            text: qsTr("Vehicle total")
            color: Theme.ink
            font.pixelSize: 15
        }
        Label {
            text: summary.controller.formatPrice(summary.controller.totalPrice)
            font.pixelSize: 27
            font.weight: Font.DemiBold
            color: Theme.ink
        }
    }
    Label {
        Layout.fillWidth: true
        text: summary.controller.description
        color: Theme.muted
        font.pixelSize: 12
        wrapMode: Text.WordWrap
    }
    PaymentSection {
        Layout.fillWidth: true
        controller: summary.controller
        compact: summary.compact
    }
}
