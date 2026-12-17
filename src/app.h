#ifndef APP_H
#define APP_H

#include <QObject>
#include <QQmlContext>

#include "api.h"
#include "settings.h"
#include "services/authservice.h"
#include "services/commandrunner.h"
#include "services/radarrindexerservice.h"
#include "services/radarrmovieservice.h"
#include "services/entitymanager.h"

class App : public QObject
{
    Q_OBJECT
    Q_PROPERTY(Settings * settings READ getSettings CONSTANT)
    Q_PROPERTY(AuthService * authService READ getAuthService CONSTANT)
    Q_PROPERTY(RadArrIndexerService * radArrIndexerService READ getRadArrIndexerService CONSTANT)
    Q_PROPERTY(RadArrMovieService * radArrMovieService READ getRadArrMovieService CONSTANT)
    Q_PROPERTY(CommandRunner * commandRunner READ getCommandRunner CONSTANT)

public:
    App(QQmlContext *context);

    Settings *getSettings() const;
    AuthService *getAuthService() const;
    RadArrIndexerService *getRadArrIndexerService() const;
    RadArrMovieService *getRadArrMovieService() const;
    CommandRunner *getCommandRunner() const;

private:
    Settings *settings;
    Api api;
    AuthService *authService;
    RadArrIndexerService *radArrIndexerService;
    RadArrMovieService *radArrMovieService;
    CommandRunner *commandRunner;
};

#endif // APP_H
