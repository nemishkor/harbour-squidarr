import QtQuick 2.0
import Sailfish.Silica 1.0
import "../components"
import nemishkor.Squidarr 1.0

Page {
    id: root

    property int entityId
    property var service: app.radArrIndexerService
    property var request: root.service.indexerRequest

    RadArrIndexer {
        id: model
        entityId: root.entityId
        Component.onCompleted: {
            app.entityManager.load(model)
        }
    }

    FullPageRequestProgress { requestInfo: root.request }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column

            x: Theme.horizontalPageMargin
            width: parent.width - 2 * Theme.horizontalPageMargin

            PageHeader {
                title: model.name
            }

            Label {
                text: "id: " + model.entityId
                font.pixelSize: Theme.fontSizeSmall
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'implementationName: ' + model.implementationName
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'implementation: ' + model.implementation
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'configContract: ' + model.configContract
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'infoLink: ' + model.infoLink
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'message: ' + model.message
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'messageType: ' + model.messageType
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'enableRss: ' + (model.enableRss ? "yes" : "no")
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'enableAutomaticSearch: ' + (model.enableAutomaticSearch ? "yes" : "no")
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'enableInteractiveSearch: ' + (model.enableInteractiveSearch ? "yes" : "no")
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'supportsRss: ' + (model.supportsRss ? "yes" : "no")
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'supportsSearch: ' + model.supportsSearch
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'priority: ' + model.priority
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }

            Label {
                text: 'downloadClientId: ' + model.downloadClientId
                color: Theme.highlightColor
                wrapMode: "WordWrap"
                width: parent.width
            }
        }
    }
}
