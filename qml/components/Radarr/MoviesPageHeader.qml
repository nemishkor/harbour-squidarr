import QtQuick 2.0
import Sailfish.Silica 1.0

Column {
    width: parent.width
    height: pageHeader.height + viewModeItem.height

    PageHeader {
        id: pageHeader

        title: qsTr("Movies")
        rightMargin: Theme.horizontalPageMargin + Theme.paddingMedium + radArrLogo.width

        RadarrIcon {
            id: radArrLogo

            anchors.right: parent.right
            anchors.rightMargin: Theme.horizontalPageMargin
            anchors.top: parent.top
            anchors.topMargin: parent.topMargin - Theme.paddingSmall
        }
    }

    BackgroundItem {
        id: viewModeItem

        width: parent.width

        onClicked: {
            var dialog = pageStack.push(
                        Qt.resolvedUrl("../../dialogs/RadArrMoviesViewModeDialog.qml"),
                        { viewMode: root.viewMode })
            dialog.accepted.connect(function() {
                app.settings.radarrMoviesViewMode = dialog.viewMode
            })
        }

        Label {
            id: viewModeLabel

            anchors.left: parent.left
            anchors.leftMargin: Theme.horizontalPageMargin
            anchors.right: parent.right
            anchors.rightMargin: Theme.horizontalPageMargin
            anchors.verticalCenter: parent.verticalCenter
            text: qsTr("View mode") + ": " + (app.settings.radarrMoviesViewMode === "list" ? qsTr("List") : qsTr("Grid"))
            color: viewModeItem.highlighted ? Theme.highlightColor : Theme.primaryColor
            truncationMode: TruncationMode.Fade
        }
    }
}
