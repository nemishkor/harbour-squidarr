import QtQuick 2.0
import Sailfish.Silica 1.0
import "../components"
import "../components/Radarr"

Page {
    id: root

    property var service: app.radArrMovieService

    Component.onCompleted: root.service.load()

    Connections {
        target: root.service
        onMoviesAreUpToDate: Notices.show(qsTr("Movies are up to date"))
        onMoviesLoadFailed: Notices.show(error ? error : qsTr("Failed to load movies"))
    }

    Loader {
        anchors.fill: parent
        active: !root.service.hasMovies
        sourceComponent: Component {
            FullPageRequestProgress { requestInfo: root.service.request }
        }
    }

    Loader {
        anchors.fill: parent
        sourceComponent: app.settings.radarrMoviesViewMode === "list" ? listComponent : gridComponent
    }

    Component {
        id: gridComponent

        SilicaGridView {
            id: gridView

            PullDownMenu {
                MenuItem {
                    text: qsTr("Refresh")
                    onClicked: root.service.refresh()
                }
            }

            header: MoviesPageHeader {}
            anchors.fill: parent
            model: root.service.model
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

            PullDownMenu {
                MenuItem {
                    text: qsTr("Refresh")
                    onClicked: root.service.refresh()
                }
            }

            header: MoviesPageHeader {}
            anchors.fill: parent
            model: root.service.model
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
