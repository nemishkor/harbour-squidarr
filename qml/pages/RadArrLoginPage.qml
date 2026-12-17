import QtQuick 2.0
import Sailfish.Silica 1.0
import nemishkor.Squidarr 1.0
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
                title: qsTr("RadArr Login")
            }

            ApiInfoModel {
                id: model
                type: ArrType.RAD_ARR
                Component.onCompleted: {
                    page.service.useApiInfoModel(model)
                }
            }

            TextField {
                id: apiUrlField

                text: {
                    var url = model.url
                    if (url === "") {
                        return "http://"
                    }
                    return url
                }

                readOnly: page.service.request.state === 1
                focus: true
                label: qsTr("API url (default port 7878)")
                inputMethodHints: Qt.ImhUrlCharactersOnly
                validator: RegExpValidator { regExp: /https?:\/\/(www\.)?[-a-zA-Z0-9@:%._\+~#=]{1,256}\.[a-zA-Z0-9()]{1,6}\b([-a-zA-Z0-9()@:%_\+.~#?&//=]*)/ }
                EnterKey.enabled: acceptableInput
                EnterKey.iconSource: "image://theme/icon-m-enter-next"
                EnterKey.onClicked: apiKeyField.focus = true
                onTextChanged: {
                    model.url = apiUrlField.text
                }
            }

            TextField {
                id: apiKeyField

                text: model.key
                readOnly: page.service.request.state === 1
                label: qsTr("API key")
                acceptableInput: text.length > 5
                onTextChanged: {
                    model.key = apiKeyField.text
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
                    onClicked: {
                        if (model.url.indexOf('/', model.url.length - 1) !== -1) {
                            model.url = model.url.substring(0, model.url.length - 1)
                        }

                        page.service.test(model)
                    }

                    enabled: page.service.request.state !== 1 && apiUrlField.acceptableInput && apiKeyField.acceptableInput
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
                text: qsTr("Detected API version:") + " " + model.version
                color: Theme.highlightColor
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
            }

            Label {
                visible: page.service.request.state === 2 && model.version !== "v3"
                text: qsTr("This application might not work correctly. APIv3 is supported")
                color: Theme.highlightColor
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
                        pageStack.animatorReplaceAbove(null, Qt.resolvedUrl("HomePage.qml"))
                    }
                }
            }
        }
    }
}
