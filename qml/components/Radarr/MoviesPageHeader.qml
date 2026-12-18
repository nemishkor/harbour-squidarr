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
    height: pageHeader.height + row.height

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

    Row {
        id: row
        width: parent.width

        BackgroundItem {
            id: viewModeItem

            width: parent.width / 2

            onClicked: {
                if (app.settings.radarrMoviesViewMode === "list")
                    app.settings.radarrMoviesViewMode = "grid"
                else
                    app.settings.radarrMoviesViewMode = "list"
            }

            Label {
                id: viewModeLabel

                anchors.left: parent.left
                anchors.leftMargin: Theme.horizontalPageMargin
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("View mode")
                color: viewModeItem.highlighted ? Theme.highlightColor : Theme.primaryColor
            }

            Image {
                source: (app.settings.radarrMoviesViewMode === "list" ? "image://theme/icon-m-menu?" : "image://theme/icon-m-add-to-grid?") + Theme.highlightColor
                anchors.left: viewModeLabel.right
                anchors.leftMargin: Theme.paddingMedium
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        ValueButton {
            id: sortByLabel

            label: qsTr("Sort by")
            value: header.sortByText(app.settings.radarrMoviesSortBy)
            width: parent.width / 2

            onClicked: {
                var dialog = pageStack.push(
                            Qt.resolvedUrl("../../dialogs/RadArrMoviesSortDialog.qml"),
                            { sortBy: app.settings.radarrMoviesSortBy })
                dialog.accepted.connect(function() {
                    app.settings.radarrMoviesSortBy = dialog.sortBy
                })
            }
        }
    }
}
