import QtQuick 2.0
import Sailfish.Silica 1.0
import nemishkor.Squidarr 1.0

Page {
    id: page

    allowedOrientations: Orientation.Portrait

    property bool hasRadArrAccount: app.settings.apiKey && app.settings.apiUrl

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column

            y: Theme.paddingMedium
            width: parent.width

            PageHeader { title: "SquidArr" }

            SectionHeader {
                text: "RadArr"
            }

            ArrType {
                id: radArr
                type: ArrType.RAD_ARR
            }

            BackgroundItem {
                width: parent.width
                Label {
                    text: qsTr("Indexers")
                    anchors.verticalCenter: parent.verticalCenter
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                }
                visible: page.hasRadArrAccount
                onClicked: pageStack.animatorPush(Qt.resolvedUrl("RadArrIndexersPage.qml"))
            }

            BackgroundItem {
                width: parent.width
                Label {
                    text: qsTr("Logout")
                    anchors.verticalCenter: parent.verticalCenter
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                }
                visible: page.hasRadArrAccount
                onClicked: pageStack.animatorPush(Qt.resolvedUrl("../dialogs/LogoutDialog.qml"), {arrApp: radArr})
            }

            BackgroundItem {
                width: parent.width
                Label {
                    text: qsTr("Login")
                    anchors.verticalCenter: parent.verticalCenter
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                }
                visible: !page.hasRadArrAccount
                onClicked: pageStack.animatorPush(Qt.resolvedUrl("RadArrLoginPage.qml"))
            }
        }

        VerticalScrollDecorator {}
    }
}
