import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ColumnLayout {
    id: payment
    required property var controller
    property bool compact: false
    readonly property var quote: controller.paymentQuote
    readonly property var methods: [qsTr("Cash Payment"), qsTr("Installment Payment"), qsTr("Bank Financing")]
    spacing: 8

    Rectangle { Layout.fillWidth: true; implicitHeight: 1; color: Theme.border }
    Label {
        text: payment.compact ? payment.methods[payment.controller.paymentMethod] : qsTr("Payment method")
        color: Theme.ink
        font.pixelSize: 18
        font.weight: Font.DemiBold
    }
    ButtonGroup { id: paymentGroup }
    ColumnLayout {
        Layout.fillWidth: true
        visible: !payment.compact
        spacing: 5
        Repeater {
            model: payment.methods
            ActionButton {
                required property int index
                required property string modelData
                objectName: payment.compact ? "" : "paymentMethod" + index
                Layout.fillWidth: true
                implicitHeight: 32
                text: modelData
                active: payment.controller.paymentMethod === index
                checkable: true
                checked: active
                ButtonGroup.group: paymentGroup
                onClicked: payment.controller.selectPayment(index)
            }
        }
    }
    Repeater {
        model: [
            {label: qsTr("Original vehicle price"), value: payment.quote.vehicle},
            {label: payment.quote.discount ? qsTr("Cash discount") : qsTr("Additional cost"),
             value: payment.quote.adjustment}
        ]
        RowLayout {
            required property var modelData
            Layout.fillWidth: true
            Label { Layout.fillWidth: true; color: Theme.muted; text: parent.modelData.label }
            Label { color: Theme.ink; text: parent.modelData.value }
        }
    }
    RowLayout {
        Layout.fillWidth: true
        Label { Layout.fillWidth: true; color: Theme.ink; text: qsTr("Final payable amount") }
        Label {
            objectName: payment.compact ? "confirmedPayable" : "displayedPayable"
            text: payment.quote.payable
            color: Theme.ok
            font.pixelSize: 23
            font.weight: Font.DemiBold
        }
    }
    Label {
        objectName: payment.compact ? "confirmedMonthly" : "displayedMonthly"
        Layout.fillWidth: true
        visible: payment.quote.months > 0
        text: qsTr("About %1 per month for %2 months").arg(payment.quote.monthly).arg(payment.quote.months)
        color: Theme.muted
        wrapMode: Text.WordWrap
    }
    Label {
        text: qsTr("Illustrative payment terms in USD")
        color: Theme.muted
        font.pixelSize: 12
    }
}
