import QtQuick 2.0
import Sailfish.Silica 1.0

Item {
    id: root

    property string movieTitle
    property int year
    property string status
    property bool hasFile
    property string posterUrl
    property string remotePosterUrl
    property bool localPosterFailed: false

    Rectangle {
        anchors.fill: parent
        color: Theme.secondaryColor
    }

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
        width: 64
        height: 64
        anchors.centerIn: parent
        visible: poster.status === Image.Null || poster.status === Image.Error
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: titleLabel.height + statusLabel.height + Theme.paddingSmall * 2.5
        color: Theme.rgba("#000000", 0.78)

        Column {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.margins: Theme.paddingSmall
            spacing: Theme.paddingSmall / 2

            Label {
                id: titleLabel
                width: parent.width
                text: root.year ? root.movieTitle + " (" + root.year + ")" : root.movieTitle
                font.pixelSize: Theme.fontSizeSmall
                truncationMode: TruncationMode.Fade
            }

            Label {
                id: statusLabel
                width: parent.width
                text: root.hasFile ? qsTr("Downloaded") : (root.status || qsTr("Unknown"))
                color: root.hasFile ? Theme.highlightColor : Theme.secondaryHighlightColor
                font.pixelSize: Theme.fontSizeExtraSmall
                truncationMode: TruncationMode.Fade
            }
        }
    }
}