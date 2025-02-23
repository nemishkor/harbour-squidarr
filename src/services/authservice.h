#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "src/api.h"
#include "src/settings.h"
#include "src/models/requestinfo.h"
#include "src/models/apiinfomodel.h"
#include "src/models/arrtype.h"

class AuthService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(RequestInfo * request READ getRequest CONSTANT)

public:
    AuthService(Api &api,
                Settings &settings,
                QObject *parent);

    Q_INVOKABLE void useApiInfoModel(ApiInfoModel *model);
    Q_INVOKABLE void test();
    Q_INVOKABLE void save();
    Q_INVOKABLE void logout(ArrType *);

    RequestInfo *getRequest() const;

private:
    // deps begin
    Api &api;
    Settings &settings;
    // deps end
    RequestInfo *request;
    ApiInfoModel *model;

public slots:
    void recieveApiInfo(QByteArray &data);

signals:
};

#endif // AUTHSERVICE_H
