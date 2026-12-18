import QtQuick 2.0
import Sailfish.Silica 1.0

Dialog {
    id: dialog

    property string sortBy: "added"
    property var sortFields: ["added", "ratings.imdb", "year", "releaseDate", "status"]

    canAccept: true
    onAccepted: {
        dialog.sortBy = list.selectedItem.value
    }

    SilicaListView {
        id: list

        header: DialogHeader { title: qsTr("Sort by") }
        anchors.fill: parent
        model: ListModel {
            ListElement { label: qsTr("Added"); value: "added" }
            ListElement { label: qsTr("IMDb rating"); value: "ratings.imdb" }
            ListElement { label: qsTr("Year"); value: "year" }
            ListElement { label: qsTr("Status"); value: "status" }
        }
        delegate: BackgroundItem {
            width: parent.width
            highlighted: dialog.sortBy === model.value
            onClicked: {
                dialog.sortBy = model.value
            }

            Label {
                text: model.label
                x: Theme.horizontalPageMargin
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
}
