#ifndef RADARRINDEXERFIELDSELECTOPTIONS_H
#define RADARRINDEXERFIELDSELECTOPTIONS_H

#include <QAbstractListModel>
#include <QJsonObject>

#include "src/models/radarrindexerfieldselectoption.h"

class RadArrIndexerFieldSelectOptions : public QAbstractListModel
{
public:
    RadArrIndexerFieldSelectOptions(QObject *parent);
    int rowCount(const QModelIndex & = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    void add(const RadArrIndexerFieldSelectOption &item);
    void add(const QJsonObject &json);

protected:
    enum Roles {
        ValueRole = Qt::UserRole + 1,
        NameRole,
        OrderRole,
        HintRole,
        DividerAfterRole,
    };
    QList<RadArrIndexerFieldSelectOption> items;
    QHash<int, QByteArray> roleNames() const override;
};

#endif // RADARRINDEXERFIELDSELECTOPTIONS_H
