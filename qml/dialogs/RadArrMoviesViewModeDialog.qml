import QtQuick 2.0
import Sailfish.Silica 1.0

Dialog {
    id: dialog

    property string viewMode: "grid"

    canAccept: true

    onAccepted: {
        dialog.viewMode = viewModeComboBox.currentIndex === 1 ? "list" : "grid"
    }

    Column {
        width: parent.width

        DialogHeader {
            title: qsTr("View mode")
            acceptText: qsTr("Apply")
        }

        ComboBox {
            id: viewModeComboBox

            label: qsTr("View mode")
            currentIndex: dialog.viewMode === "list" ? 1 : 0

            menu: ContextMenu {
                MenuItem { text: qsTr("Grid") }
                MenuItem { text: qsTr("List") }
            }
        }
    }
}
