import QtQuick 2.0
import Sailfish.Silica 1.0
import "../components"
import "../components/Radarr"

Page {
    id: root

    property var service: app.radArrMovieService
    property var moviesModel: root.service.model
    property string viewMode: "grid"

    FullPageRequestProgress { requestInfo: root.service.request }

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

        anchors.top: pageHeader.bottom
        width: parent.width

        onClicked: {
            var dialog = pageStack.push(
                        Qt.resolvedUrl("../dialogs/RadArrMoviesViewModeDialog.qml"),
                        { viewMode: root.viewMode })
            dialog.accepted.connect(function() {
                root.viewMode = dialog.viewMode
            })
        }

        Label {
            id: viewModeLabel

            anchors.left: parent.left
            anchors.leftMargin: Theme.horizontalPageMargin
            anchors.right: viewModeIcon.left
            anchors.rightMargin: Theme.paddingMedium
            anchors.verticalCenter: parent.verticalCenter
            text: qsTr("View mode") + ": " + (root.viewMode === "list" ? qsTr("List") : qsTr("Grid"))
            color: viewModeItem.highlighted ? Theme.highlightColor : Theme.primaryColor
            truncationMode: TruncationMode.Fade
        }

        Icon {
            id: viewModeIcon

            anchors.right: parent.right
            anchors.rightMargin: Theme.horizontalPageMargin
            anchors.verticalCenter: parent.verticalCenter
            source: "image://theme/icon-m-right"
            color: viewModeItem.highlighted ? Theme.highlightColor : Theme.primaryColor
        }
    }

    Loader {
        anchors.top: viewModeItem.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        sourceComponent: root.viewMode === "list" ? listComponent : gridComponent
    }

    Component {
        id: gridComponent

        SilicaGridView {
            id: gridView

            anchors.fill: parent
            model: root.moviesModel
            currentIndex: -1
            quickScroll: false
            cellWidth: Math.floor(width / 2)
            cellHeight: cellWidth * 1.55

            delegate: RadArrMovieGridItem {
                width: gridView.cellWidth
                height: gridView.cellHeight
                movieTitle: model.title
                year: model.year
                status: model.status
                hasFile: model.hasFile
                posterUrl: model.posterUrl
                remotePosterUrl: model.remotePosterUrl
            }

            ViewPlaceholder {
                enabled: gridView.count === 0 && root.service.request.state === 2
                text: qsTr("There are no movies")
            }

            ScrollDecorator { flickable: gridView; color: Theme.primaryColor }
        }
    }

    Component {
        id: listComponent

        SilicaListView {
            id: listView

            anchors.fill: parent
            model: root.moviesModel
            currentIndex: -1
            quickScroll: false

            delegate: RadArrMovieListItem {
                width: listView.width
                movieTitle: model.title
                year: model.year
                status: model.status
                hasFile: model.hasFile
                posterUrl: model.posterUrl
                remotePosterUrl: model.remotePosterUrl
            }

            ViewPlaceholder {
                enabled: listView.count === 0 && root.service.request.state === 2
                text: qsTr("There are no movies")
            }

            ScrollDecorator { flickable: listView; color: Theme.primaryColor }
        }
    }
}
