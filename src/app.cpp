#include "app.h"

App::App(QQmlContext *context) :
    QObject(nullptr),
    settings(new Settings(this)),
    api(*settings, this),
    authService(new AuthService(api, *settings, this)),
    radArrIndexerService(new RadArrIndexerService(api, this)),
    radArrMovieService(new RadArrMovieService(api, *settings, this)),
    commandRunner(new CommandRunner(&api, this))
{
    context->setContextProperty("app", this);

    qRegisterMetaType<RadArrIndexesListModel*>("RadArrIndexesListModel*");
    qRegisterMetaType<RadArrMoviesListModel*>("RadArrMoviesListModel*");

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

RadArrMovieService *App::getRadArrMovieService() const
{
    return radArrMovieService;
}

CommandRunner *App::getCommandRunner() const
{
    return commandRunner;
}
