import QtQuick 2.0
import Sailfish.Silica 1.0
import nemishkor.Squidarr 1.0
import "../components"

Page {
    id: page

    allowedOrientations: Orientation.Portrait

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column

            width: page.width
            spacing: Theme.paddingLarge

            PageHeader {
                title: qsTr("Logout")
                description: "RadArr"
            }

            Label {
                text: qsTr("Do you want to logout and forget credentials to your RadArr service?")
                color: Theme.highlightColor
                wrapMode: Text.Wrap
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
            }

            ButtonLayout {
                Button {
                    text: qsTr("Confirm")
                    onClicked: {
                        app.authService.logout(appType)
                        pageStack.animatorReplaceAbove(null, Qt.resolvedUrl("HomePage.qml"))
                    }

                    ArrType {
                        id: appType
                        type: ArrType.RAD_ARR
                    }
                }
            }
        }
    }
}
