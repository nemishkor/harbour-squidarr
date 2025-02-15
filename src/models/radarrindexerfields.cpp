#include "radarrindexerfields.h"

RadArrIndexerFields::RadArrIndexerFields(QObject *parent) : QAbstractListModel(parent)
{

}

int RadArrIndexerFields::rowCount(const QModelIndex &) const
{
    return items.size();
}

QVariant RadArrIndexerFields::data(const QModelIndex &index, int role) const
{
    if (index.row() < 0 || index.row() >= items.count())
        return QVariant();
    const RadArrIndexerField &item = items[index.row()];
    if(role == OrderRole)
        return item.getOrder();
    if(role == NameRole)
        return item.getName();
    if(role == LabelRole)
        return item.getLabel();
    if(role == HelpTextRole)
        return item.getHelpText();
    if(role == ValueRole)
        return item.getValue();
    if(role == TypeRole)
        return item.getType();
    if(role == AdvancedRole)
        return item.getAdvanced();
    if(role == SelectOptionsProviderActionRole)
        return item.getSelectOptionsProviderAction();
    if(role == SectionRole)
        return item.getSection();
    if(role == HiddenRole)
        return item.getHidden();
    if(role == PrivacyRole)
        return item.getPrivacy();
    if(role == PlaceholderRole)
        return item.getPlaceholder();
    if(role == IsFloatRole)
        return item.getIsFloat();
    return QVariant();
}

void RadArrIndexerFields::add(const RadArrIndexerField &item)
{
    beginInsertRows(QModelIndex(), rowCount(), rowCount());
    items.append(item);
    endInsertRows();
}

void RadArrIndexerFields::add(const QJsonObject &json)
{
    RadArrIndexerField item;
    item.setOrder(json["order"].toInt());
    item.setName(json["name"].toString());
    item.setLabel(json["label"].toString());
    item.setUnit(json["unit"].toString());
    item.setHelpText(json["helpText"].toString());
    item.setHelpTextWarning(json["helpTextWarning"].toString());
    item.setHelpLink(json["helpLink"].toString());
    item.setValue(json["value"].toString());
    item.setType(json["type"].toString());
    item.setAdvanced(json["advanced"].toBool());
    item.setSelectOptionsProviderAction(json["selectOptionsProviderAction"].toString());
    item.setSection(json["section"].toString());
    item.setHidden(json["hidden"].toString());
    item.setPrivacy(json["privacy"].toString());
    item.setPlaceholder(json["placeholder"].toString());
    item.setIsFloat(json["isFloat"].toBool());
    add(item);
}

QHash<int, QByteArray> RadArrIndexerFields::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[ValueRole] = "order";
    roles[NameRole] = "name";
    roles[LabelRole] = "label";
    roles[UnitRole] = "unit";
    roles[HelpTextRole] = "helpText";
    roles[HelpTextWarningRole] = "helpTextWarning";
    roles[HelpLinkRole] = "helpLink";
    roles[ValueRole] = "value";
    roles[TypeRole] = "type";
    roles[AdvancedRole] = "advanced";
    roles[SelectOptionsProviderActionRole] = "selectOptionsProviderAction";
    roles[SectionRole] = "section";
    roles[HiddenRole] = "hidden";
    roles[PrivacyRole] = "privacy";
    roles[PlaceholderRole] = "placeholder";
    roles[IsFloatRole] = "isFloat";
    return roles;
}
