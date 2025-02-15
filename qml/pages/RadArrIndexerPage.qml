import QtQuick 2.0
import Sailfish.Silica 1.0
import "../components"
import nemishkor.Squidarr 1.0

Page {
    id: root

    property int entityId
    property var service: app.radArrIndexerService
    property var request: root.service.indexerRequest
    property var model: root.service.indexer

    Component.onCompleted: {
        console.error("root.entityId", root.entityId)
        root.service.loadIndexer(root.entityId)
    }

    FullPageRequestProgress { requestInfo: root.request }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column

            y: Theme.paddingMedium
            x: Theme.horizontalPageMargin
            width: parent.width - 2 * Theme.horizontalPageMargin

            PageHeader {
                title: root.model.name
            }

            Label {
                text: "id: " + root.model.id
                font.pixelSize: Theme.fontSizeSmall
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'implementationName: ' + root.model.implementationName
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'implementation: ' + root.model.implementation
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'configContract: ' + root.model.configContract
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'infoLink: ' + root.model.infoLink
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'message: ' + root.model.message
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'messageType: ' + root.model.messageType
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'enableRss: ' + (root.model.enableRss ? "yes" : "no")
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'enableAutomaticSearch: ' + (root.model.enableAutomaticSearch ? "yes" : "no")
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'enableInteractiveSearch: ' + (root.model.enableInteractiveSearch ? "yes" : "no")
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'supportsRss: ' + (root.model.supportsRss ? "yes" : "no")
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'supportsSearch: ' + root.model.supportsSearch
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'priority: ' + root.model.priority
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'downloadClientId: ' + root.model.downloadClientId
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }
        }
    }
}
