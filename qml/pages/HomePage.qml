import QtQuick 2.0
import Sailfish.Silica 1.0
import nemishkor.Squidarr 1.0
import "../components/Radarr"

Page {
    id: page

    property bool hasRadArrAccount: app.settings.apiKey && app.settings.apiUrl

    allowedOrientations: Orientation.Portrait

    Image {
        source: "qrc:/images/octopus.svg"
        width: parent.width
        height: parent.width
        opacity: 0.2
        sourceSize: Qt.size(img.sourceSize.width * 3, img.sourceSize.height * 3)
        x: width * 0.1
        y: -width * 0.7

        Image {
            id: img

            source: parent.source
            width: 0
            height: 0
        }

        transform: Rotation {
            origin.x: 0
            origin.y: 0
            angle: 35
        }

    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column

            width: parent.width

            PageHeader {
                title: "SquidArr"
            }

            SectionHeader {
                text: "RadArr"
                width: parent.width - x * 2 - radArrLogo.width - Theme.paddingMedium

                RadarrIcon {
                    id: radArrLogo

                    anchors.left: parent.right
                    anchors.leftMargin: Theme.paddingMedium
                    anchors.top: parent.top
                    anchors.topMargin: parent.height / 2 - 32
                }
            }

            ArrType {
                id: radArr

                type: ArrType.RAD_ARR
            }

            BackgroundItem {
                width: parent.width
                visible: page.hasRadArrAccount
                onClicked: pageStack.animatorPush(Qt.resolvedUrl("RadArrMoviesPage.qml"))

                Label {
                    text: qsTr("Movies")
                    anchors.verticalCenter: parent.verticalCenter
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                }

            }

            BackgroundItem {
                width: parent.width
                visible: page.hasRadArrAccount
                onClicked: pageStack.animatorPush(Qt.resolvedUrl("RadArrIndexersPage.qml"))

                Label {
                    text: qsTr("Indexers")
                    anchors.verticalCenter: parent.verticalCenter
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                }

            }

            BackgroundItem {
                width: parent.width
                visible: page.hasRadArrAccount
                onClicked: pageStack.animatorPush(Qt.resolvedUrl("../dialogs/LogoutDialog.qml"), {
                    "arrApp": radArr
                })

                Label {
                    text: qsTr("Logout")
                    anchors.verticalCenter: parent.verticalCenter
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                }

            }

            BackgroundItem {
                width: parent.width
                visible: !page.hasRadArrAccount
                onClicked: pageStack.animatorPush(Qt.resolvedUrl("RadArrLoginPage.qml"))

                Label {
                    text: qsTr("Login")
                    anchors.verticalCenter: parent.verticalCenter
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                }

            }

        }

        VerticalScrollDecorator {
        }

    }

}
