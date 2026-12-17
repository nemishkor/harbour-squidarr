import QtQuick 2.0
import Sailfish.Silica 1.0
import "../components"
import "../components/Radarr"

Page {
    id: root

    property var service: app.radArrMovieService

    FullPageRequestProgress { requestInfo: root.service.request }

    SilicaGridView {
        id: gridView

        anchors.fill: parent
        model: root.service.model
        currentIndex: -1
        width: parent.width
        quickScroll: false
        cellWidth: Math.floor(width / 2)
        cellHeight: cellWidth * 1.55

        header: PageHeader {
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
