import QtQuick 2.0
import Sailfish.Silica 1.0
import "../components"

Page {
    id: root

    property string title
    property var service: app.radArrIndexerService

    FullPageRequestProgress { requestInfo: root.service.request }

    SilicaListView {
        id: listView

        anchors.fill: parent
        model: root.service.model
        currentIndex: -1 // otherwise currentItem will steal focus
        width: parent.width
        quickScroll: false

        header: PageHeader {
            title: qsTr("RadArr Indexers")
        }

        delegate: RadArrIndexerListItem {
            indexId: model.id
            name: model.name
            implementationName: model.implementationName
            implementation: model.implementation
            configContract: model.configContract
            infoLink: model.infoLink
            message: model.message
            messageType: model.messageType
            enableRss: model.enableRss
            enableAutomaticSearch: model.enableAutomaticSearch
            enableInteractiveSearch: model.enableInteractiveSearch
            supportsRss: model.supportsRss
            supportsSearch: model.supportsSearch
            protocol: model.protocol
            priority: model.priority
            downloadClientId: model.downloadClientId
            onClicked: pageStack.animatorPush(Qt.resolvedUrl("./RadArrIndexerPage.qml"), {entityId: model.id})
        }

        ViewPlaceholder {
            enabled: listView.count === 0 && root.service.request.state === 2
            text: qsTr("There are no indexes")
        }

        ScrollDecorator { flickable: listView; color: Theme.primaryColor }
    }
}
