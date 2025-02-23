import QtQuick 2.0
import Sailfish.Silica 1.0
import nemishkor.Squidarr 1.0

Dialog {
    id: dialog

    acceptDestinationAction: PageStackAction.Pop
    onAccepted: {
        app.authService.logout(arrApp)
    }

    property ArrType arrApp

    Column {
         width: parent.width

         DialogHeader {
            acceptText: qsTr("Logout")
         }

         Label {
             text: {
                 var tr = qsTr("Do you want to logout and forget credentials to your Arr service?")
                 switch (dialog.arrApp.type) {
                 case ArrType.RAD_ARR:
                     return tr.replace("Arr", "RadArr")
                 case ArrType.LID_ARR:
                     return tr.replace("Arr", "LidArr")
                 case ArrType.READ_ARR:
                     return tr.replace("Arr", "ReadArr")
                 case ArrType.SON_ARR:
                     return tr.replace("Arr", "SonArr")
                 }

                 return tr
             }

             color: Theme.highlightColor
             wrapMode: Text.Wrap
             x: Theme.horizontalPageMargin
             width: parent.width - 2 * Theme.horizontalPageMargin
         }
     }
}
