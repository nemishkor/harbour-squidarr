#ifdef QT_QML_DEBUG
#include <QtQuick>
#endif

#include <sailfishapp.h>

#include "src/app.h"
#include "src/logger.h"
#include "src/models/apiinfomodel.h"
#include "src/models/arrtype.h"
#include "src/models/radarrindexer.h"

int main(int argc, char *argv[])
{
    // Set up QML engine.
    QScopedPointer<QGuiApplication> guiApp(SailfishApp::application(argc, argv));
    QScopedPointer<QQuickView> view(SailfishApp::createView());

    guiApp->setOrganizationName("nemishkor");

//    Logger::get().init();
    Logger::logSystemInfo();

    qInfo() << "applicationName" << guiApp->applicationName();
    qInfo() << "organizationName" << guiApp->organizationName();

    qmlRegisterType<ApiInfoModel>("nemishkor.Squidarr", 1, 0, "ApiInfoModel");
    qmlRegisterType<ArrType>("nemishkor.Squidarr", 1, 0, "ArrType");
    qmlRegisterType<RadArrIndexer>("nemishkor.Squidarr", 1, 0, "RadArrIndexer");

    App app(view.data()->rootContext());

    view->setSource(SailfishApp::pathTo("qml/harbour-squidarr.qml"));
    view->show();

    return guiApp->exec();
}
