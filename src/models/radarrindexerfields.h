#ifndef RADARRINDEXERFIELDS_H
#define RADARRINDEXERFIELDS_H

#include <QAbstractListModel>

#include "src/models/radarrindexerfield.h"
#include "src/models/radarrindexerfieldselectoptions.h"

class RadArrIndexerFields : public QAbstractListModel
{
public:
    RadArrIndexerFields(QObject *parent);
    int rowCount(const QModelIndex & = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    void add(const RadArrIndexerField &item);
    void add(const QJsonObject &json);

protected:
    enum Roles {
        OrderRole = Qt::UserRole + 1,
        NameRole,
        LabelRole,
        UnitRole,
        HelpTextRole,
        HelpTextWarningRole,
        HelpLinkRole,
        ValueRole,
        TypeRole,
        AdvancedRole,
//        SelectOptionsRole,
        SelectOptionsProviderActionRole,
        SectionRole,
        HiddenRole,
        PrivacyRole,
        PlaceholderRole,
        IsFloatRole,
    };
    QList<RadArrIndexerField> items;
    QHash<int, QByteArray> roleNames() const override;
};

#endif // RADARRINDEXERFIELDS_H
