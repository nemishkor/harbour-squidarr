import QtQuick 2.0
import Sailfish.Silica 1.0

Column {
    id: header

    function sortByText(sortBy) {
        if (sortBy === "ratings.imdb")
            return qsTr("IMDb rating")
        if (sortBy === "year")
            return qsTr("Year")
        if (sortBy === "releaseDate")
            return qsTr("Release date")
        if (sortBy === "status")
            return qsTr("Status")
        return qsTr("Added")
    }

    width: parent.width
    height: pageHeader.height + viewModeItem.height + sortByItem.height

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
                        { viewMode: app.settings.radarrMoviesViewMode })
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

    BackgroundItem {
        id: sortByItem

        width: parent.width

        onClicked: {
            var dialog = pageStack.push(
                        Qt.resolvedUrl("../../dialogs/RadArrMoviesSortDialog.qml"),
                        { sortBy: app.settings.radarrMoviesSortBy })
            dialog.accepted.connect(function() {
                app.settings.radarrMoviesSortBy = dialog.sortBy
            })
        }

        Label {
            id: sortByLabel

            anchors.left: parent.left
            anchors.leftMargin: Theme.horizontalPageMargin
            anchors.right: parent.right
            anchors.rightMargin: Theme.horizontalPageMargin
            anchors.verticalCenter: parent.verticalCenter
            text: qsTr("Sort by") + ": " + header.sortByText(app.settings.radarrMoviesSortBy)
            color: sortByItem.highlighted ? Theme.highlightColor : Theme.primaryColor
            truncationMode: TruncationMode.Fade
        }
    }
}
