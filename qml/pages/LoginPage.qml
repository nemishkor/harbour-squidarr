import QtQuick 2.0
import Sailfish.Silica 1.0
import "../components"

Page {
    id: page

    allowedOrientations: Orientation.Portrait

    property var service: app.authService

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column

            width: page.width
            spacing: Theme.paddingLarge

            PageHeader {
                title: qsTr("Login")
            }

            TextField {
                id: apiUrlField

                text: page.service.model.url
                readOnly: page.service.state === 1
                focus: true
                label: qsTr("API url")
                EnterKey.iconSource: "image://theme/icon-m-enter-next"
                EnterKey.onClicked: apiKeyField.focus = true
                onTextChanged: {
                    page.service.model.url = apiUrlField.text
                }
            }

            TextField {
                id: apiKeyField

                text: page.service.model.key
                readOnly: page.service.request.state === 1
                label: qsTr("API key")
                onTextChanged: {
                    page.service.model.key = apiKeyField.text
                }
            }

            Label {
                x: Theme.horizontalPageMargin
                color: Theme.highlightColor
                text: qsTr("Be aware. API URL and key are stored unencrypted")
                width: parent.width - 2 * Theme.horizontalPageMargin
                wrapMode: "WordWrap"
            }

            ButtonLayout {
                Button {
                    text: qsTr("Test connection")
                    onClicked: page.service.test()
                    enabled: page.service.request.state !== 1
                }
            }

            BusyIndicator {
                visible: page.service.request.state === 1
                running: true
                size: BusyIndicatorSize.Large
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Label {
                visible: page.service.request.state === 3
                text: page.service.request.error === "" ? qsTr("Oops. Unknown error") : page.service.request.error
                color: Theme.errorColor
                wrapMode: Text.Wrap
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
            }

            Label {
                visible: page.service.request.state === 2
                text: qsTr("Detected API version:") + " " + page.service.model.version
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
            }

            Label {
                visible: page.service.request.state === 2 && page.service.model.version !== "v3"
                text: qsTr("This application might not work correctly. APIv3 is supported")
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                wrapMode: Text.Wrap
            }

            ButtonLayout {
                Button {
                    visible: page.service.request.state === 2
                    text: qsTr("Save and continue")
                    onClicked: {
                        page.service.save()
                        pageStack.animatorReplace(Qt.resolvedUrl("MenuPage.qml"))
                    }
                }
            }
        }
    }
}
