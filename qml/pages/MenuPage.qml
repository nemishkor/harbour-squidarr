import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: page

    allowedOrientations: Orientation.Portrait

    ListModel {
        id: pagesModel

        ListElement {
            page: "RadArrIndexersPage.qml"
            title: "Indexers"
            section: "RadArr"
        }
    }

    SilicaListView {
        id: listView
        anchors.fill: parent
        model: pagesModel
        header: PageHeader { title: "SquidArr" }
        section {
            property: 'section'
            delegate: SectionHeader {
                text: section
            }
        }
        delegate: BackgroundItem {
            width: listView.width
            Label {
                text: model.title
                anchors.verticalCenter: parent.verticalCenter
                x: Theme.horizontalPageMargin
            }
            onClicked: pageStack.animatorPush(Qt.resolvedUrl(page))
        }
        VerticalScrollDecorator {}
    }
}
