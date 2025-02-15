#include "radarrindexeslistmodel.h"

RadArrIndexesListModel::RadArrIndexesListModel(QObject *parent) : QAbstractListModel(parent)
{

}

int RadArrIndexesListModel::rowCount(const QModelIndex &) const
{
    return items.size();
}

QVariant RadArrIndexesListModel::data(const QModelIndex &index, int role) const
{
    if (index.row() < 0 || index.row() >= items.count())
        return QVariant();
    const RadArrIndexListItem &item = items[index.row()];
    if(role == IdRole)
        return item.getId();
    if(role == NameRole)
        return item.getName();
    if(role == ImplementationNameRole)
        return item.getImplementationName();
    if(role == ImplementationRole)
        return item.getImplementation();
    if(role == ConfigContractRole)
        return item.getConfigContract();
    if(role == InfoLinkRole)
        return item.getInfoLink();
    if(role == MessageRole)
        return item.getMessage();
    if(role == MessageTypeRole)
        return item.getMessageType();
    if(role == EnableRssRole)
        return item.getEnableRss();
    if(role == EnableAutomaticSearchRole)
        return item.getEnableAutomaticSearch();
    if(role == EnableInteractiveSearchRole)
        return item.getEnableInteractiveSearch();
    if(role == SupportsRssRole)
        return item.getSupportsRss();
    if(role == SupportsSearchRole)
        return item.getSupportsSearch();
    if(role == ProtocolRole)
        return item.getProtocol();
    if(role == PriorityRole)
        return item.getPriority();
    if(role == DownloadClientIdRole)
        return item.getDownloadClientId();
    return QVariant();
}

void RadArrIndexesListModel::add(const RadArrIndexListItem &item)
{
    beginInsertRows(QModelIndex(), rowCount(), rowCount());
    items.append(item);
    endInsertRows();
}

void RadArrIndexesListModel::add(const QJsonDocument &json)
{
    qDebug() << "RadArrIndexesListModel: add with JSON document";
    QJsonArray jsonItems = json.array();

    for (QJsonArray::const_iterator it = jsonItems.constBegin(); it != jsonItems.constEnd(); it++) {
        QJsonObject jsonObj = (*it).toObject();
        add((*it).toObject());
    }
    qDebug() << "MediaListModel: add with JSON document - done";
}

void RadArrIndexesListModel::add(const QJsonObject &json)
{
    RadArrIndexListItem item;
    item.setId(json["id"].toInt());
    item.setName(json["name"].toString());
    item.setImplementationName(json["implementationName"].toString());
    item.setImplementation(json["implementation"].toString());
    item.setConfigContract(json["configContract"].toString());
    item.setInfoLink(json["infoLink"].toString());
    item.setMessage(json["message"].toObject()["message"].toString());
    item.setMessageType(json["message"].toObject()["type"].toString());
    item.setEnableRss(json["enableRss"].toBool());
    item.setEnableAutomaticSearch(json["enableAutomaticSearch"].toBool());
    item.setEnableInteractiveSearch(json["enableInteractiveSearch"].toBool());
    item.setSupportsRss(json["supportsRss"].toBool());
    item.setSupportsSearch(json["supportsSearch"].toBool());
    item.setProtocol(json["protocol"].toString());
    item.setPriority(json["priority"].toInt());
    item.setDownloadClientId(json["downloadClientId"].toInt());
    add(item);
}

QHash<int, QByteArray> RadArrIndexesListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[NameRole] = "name";
    roles[ImplementationNameRole] = "implementationName";
    roles[ImplementationRole] = "implementation";
    roles[ConfigContractRole] = "configContract";
    roles[InfoLinkRole] = "infoLink";
    roles[MessageRole] = "message";
    roles[MessageTypeRole] = "messageType";
    roles[EnableRssRole] = "enableRss";
    roles[EnableAutomaticSearchRole] = "enableAutomaticSearch";
    roles[EnableInteractiveSearchRole] = "enableInteractiveSearch";
    roles[SupportsRssRole] = "supportsRss";
    roles[SupportsSearchRole] = "supportsSearch";
    roles[ProtocolRole] = "protocol";
    roles[PriorityRole] = "priority";
    roles[DownloadClientIdRole] = "downloadClientId";
    return roles;
}
