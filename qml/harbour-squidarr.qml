import QtQuick 2.0
import Sailfish.Silica 1.0
import "pages"

ApplicationWindow {

    function isAuthorized(){
        return app.settings.apiKey && app.settings.apiUrl;
    }

    initialPage: Qt.resolvedUrl(isAuthorized() ? "pages/MenuPage.qml" : "pages/LoginPage.qml")
    cover: Qt.resolvedUrl("cover/CoverPage.qml")
    allowedOrientations: defaultAllowedOrientations
}
