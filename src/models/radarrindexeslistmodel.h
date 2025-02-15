#ifndef RADARRINDEXESLISTMODEL_H
#define RADARRINDEXESLISTMODEL_H

#include <QDebug>
#include <QAbstractListModel>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "src/models/radarrindexlistitem.h"

class RadArrIndexesListModel : public QAbstractListModel
{
public:
    RadArrIndexesListModel(QObject *parent);
    int rowCount(const QModelIndex & = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    void add(const RadArrIndexListItem &item);
    void add(const QJsonDocument &json);
    void add(const QJsonObject &json);

protected:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        ImplementationNameRole,
        ImplementationRole,
        ConfigContractRole,
        InfoLinkRole,
        MessageRole,
        MessageTypeRole,
        EnableRssRole,
        EnableAutomaticSearchRole,
        EnableInteractiveSearchRole,
        SupportsRssRole,
        SupportsSearchRole,
        ProtocolRole,
        PriorityRole,
        DownloadClientIdRole,
    };
    QList<RadArrIndexListItem> items;
    QHash<int, QByteArray> roleNames() const override;
};

#endif // RADARRINDEXESLISTMODEL_H
