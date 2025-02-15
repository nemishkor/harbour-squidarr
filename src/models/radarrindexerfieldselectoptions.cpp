#include "radarrindexerfieldselectoptions.h"

RadArrIndexerFieldSelectOptions::RadArrIndexerFieldSelectOptions(QObject *parent) : QAbstractListModel(parent)
{

}

int RadArrIndexerFieldSelectOptions::rowCount(const QModelIndex &) const
{
    return items.size();
}

QVariant RadArrIndexerFieldSelectOptions::data(const QModelIndex &index, int role) const
{
    if (index.row() < 0 || index.row() >= items.count())
        return QVariant();
    const RadArrIndexerFieldSelectOption &item = items[index.row()];
    if(role == ValueRole)
        return item.getValue();
    if(role == NameRole)
        return item.getName();
    if(role == OrderRole)
        return item.getOrder();
    if(role == HintRole)
        return item.getHint();
    if(role == DividerAfterRole)
        return item.getDividerAfter();
    return QVariant();
}

void RadArrIndexerFieldSelectOptions::add(const RadArrIndexerFieldSelectOption &item)
{
    beginInsertRows(QModelIndex(), rowCount(), rowCount());
    items.append(item);
    endInsertRows();
}

void RadArrIndexerFieldSelectOptions::add(const QJsonObject &json)
{
    RadArrIndexerFieldSelectOption item;
    item.setValue(json["value"].toInt());
    item.setName(json["name"].toString());
    item.setOrder(json["order"].toInt());
    item.setHint(json["hint"].toString());
    item.setDividerAfter(json["dividerAfter"].toBool());
    add(item);
}

QHash<int, QByteArray> RadArrIndexerFieldSelectOptions::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[ValueRole] = "value";
    roles[NameRole] = "name";
    roles[OrderRole] = "order";
    roles[HintRole] = "hint";
    roles[DividerAfterRole] = "dividerAfter";
    return roles;
}
