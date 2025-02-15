#include "app.h"

App::App(QQmlContext *context) :
    QObject(nullptr),
    settings(new Settings(this)),
    api(*settings, this),
    authService(new AuthService(api, *settings, this)),
    radArrIndexerService(new RadArrIndexerService(api, this))
{
    context->setContextProperty("app", this);

    qRegisterMetaType<RadArrIndexesListModel*>("RadArrIndexesListModel*");

    qInfo() << "app build is done";
}

Settings *App::getSettings() const
{
    return settings;
}

AuthService *App::getAuthService() const
{
    return authService;
}

RadArrIndexerService *App::getRadArrIndexerService() const
{
    return radArrIndexerService;
}
