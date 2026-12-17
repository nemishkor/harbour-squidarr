import QtQuick 2.0
import Sailfish.Silica 1.0

ListItem {
    id: root

    property string movieTitle
    property int year
    property string status
    property bool hasFile
    property string posterUrl
    property string remotePosterUrl
    property bool localPosterFailed: false

    contentHeight: Math.max(poster.height + 2 * Theme.paddingMedium, Theme.itemSizeLarge)

    Rectangle {
        id: posterBackground

        y: Theme.paddingMedium
        x: Theme.horizontalPageMargin
        width: Theme.itemSizeExtraLarge * 0.7
        height: width * 1.5
        color: Theme.rgba(Theme.secondaryColor, Theme.highlightBackgroundOpacity)

        Image {
            id: poster

            anchors.fill: parent
            fillMode: Image.PreserveAspectCrop
            asynchronous: true
            source: root.localPosterFailed || !root.posterUrl ? root.remotePosterUrl : root.posterUrl
            opacity: status === Image.Ready ? 1.0 : 0.0

            Behavior on opacity {
                FadeAnimation { duration: 400 }
            }

            onStatusChanged: {
                if (status === Image.Error && !root.localPosterFailed && root.posterUrl && root.remotePosterUrl)
                    root.localPosterFailed = true
            }
        }

        Icon {
            source: "image://theme/icon-m-image"
            anchors.centerIn: parent
            visible: poster.status === Image.Null || poster.status === Image.Error
        }
    }

    Column {
        anchors.left: posterBackground.right
        anchors.leftMargin: Theme.paddingMedium
        anchors.right: parent.right
        anchors.rightMargin: Theme.horizontalPageMargin
        anchors.verticalCenter: posterBackground.verticalCenter
        spacing: Theme.paddingSmall / 2

        Label {
            text: root.movieTitle
            font.pixelSize: Theme.fontSizeMedium
            wrapMode: "WordWrap"
            width: parent.width
        }

        Label {
            visible: !!root.year
            text: root.year
            color: Theme.secondaryColor
            font.pixelSize: Theme.fontSizeSmall
            width: parent.width
        }

        Label {
            text: root.hasFile ? qsTr("Downloaded") : (root.status || qsTr("Unknown"))
            color: root.hasFile ? Theme.highlightColor : Theme.secondaryHighlightColor
            font.pixelSize: Theme.fontSizeExtraSmall
            truncationMode: TruncationMode.Fade
            width: parent.width
        }
    }
}
