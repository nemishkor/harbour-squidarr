#ifndef APP_H
#define APP_H

#include <QObject>
#include <QQmlContext>

#include "api.h"
#include "settings.h"
#include "services/authservice.h"
#include "services/radarrindexerservice.h"

class App : public QObject
{
    Q_OBJECT
    Q_PROPERTY(Settings * settings READ getSettings CONSTANT)
    Q_PROPERTY(AuthService * authService READ getAuthService CONSTANT)
    Q_PROPERTY(RadArrIndexerService * radArrIndexerService READ getRadArrIndexerService CONSTANT)

public:
    App(QQmlContext *context);

    Settings *getSettings() const;

    AuthService *getAuthService() const;

    RadArrIndexerService *getRadArrIndexerService() const;

private:
    Settings *settings;
    Api api;
    AuthService *authService;
    RadArrIndexerService *radArrIndexerService;

};

#endif // APP_H
