import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: page

    allowedOrientations: Orientation.Portrait
    property bool hasRadArrAccount: app.settings.apiKey && app.settings.apiUrl

    onHasRadArrAccountChanged: {
        fillRadArrMenuItems()
    }

    function fillRadArrMenuItems() {
        var count = pagesModel.count
        var sectionName = "RadArr"
        for (var i = 0; i < count; i++) {
            if (pagesModel.get(i).section === sectionName) {
                pagesModel.remove(i)
            }
        }
        console.log("hasRadArrAccount", hasRadArrAccount)
        if (hasRadArrAccount) {
            pagesModel.append({
                page: "RadArrIndexersPage.qml",
                title: "Indexers",
                section: sectionName
            })
        } else {
            pagesModel.append({
                page: "RadArrLoginPage.qml",
                title: "Login",
                section: sectionName
            })
        }
    }

    Component.onCompleted: {
        fillRadArrMenuItems()
    }

    ListModel {
        id: pagesModel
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
