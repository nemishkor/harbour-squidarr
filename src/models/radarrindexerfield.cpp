#include "radarrindexerfield.h"

RadArrIndexerField::RadArrIndexerField()
{

}

int RadArrIndexerField::getOrder() const
{
    return order;
}

void RadArrIndexerField::setOrder(int newOrder)
{
    order = newOrder;
}

const QString &RadArrIndexerField::getName() const
{
    return name;
}

void RadArrIndexerField::setName(const QString &newName)
{
    name = newName;
}

const QString &RadArrIndexerField::getLabel() const
{
    return label;
}

void RadArrIndexerField::setLabel(const QString &newLabel)
{
    label = newLabel;
}

const QString &RadArrIndexerField::getUnit() const
{
    return unit;
}

void RadArrIndexerField::setUnit(const QString &newUnit)
{
    unit = newUnit;
}

const QString &RadArrIndexerField::getHelpText() const
{
    return helpText;
}

void RadArrIndexerField::setHelpText(const QString &newHelpText)
{
    helpText = newHelpText;
}

const QString &RadArrIndexerField::getHelpTextWarning() const
{
    return helpTextWarning;
}

void RadArrIndexerField::setHelpTextWarning(const QString &newHelpTextWarning)
{
    helpTextWarning = newHelpTextWarning;
}

const QString &RadArrIndexerField::getHelpLink() const
{
    return helpLink;
}

void RadArrIndexerField::setHelpLink(const QString &newHelpLink)
{
    helpLink = newHelpLink;
}

const QString &RadArrIndexerField::getValue() const
{
    return value;
}

void RadArrIndexerField::setValue(const QString &newValue)
{
    value = newValue;
}

const QString &RadArrIndexerField::getType() const
{
    return type;
}

void RadArrIndexerField::setType(const QString &newType)
{
    type = newType;
}

bool RadArrIndexerField::getAdvanced() const
{
    return advanced;
}

void RadArrIndexerField::setAdvanced(bool newAdvanced)
{
    advanced = newAdvanced;
}

RadArrIndexerFieldSelectOptions *RadArrIndexerField::getSelectOptions() const
{
    return selectOptions;
}

void RadArrIndexerField::setSelectOptions(RadArrIndexerFieldSelectOptions *newSelectOptions)
{
    selectOptions = newSelectOptions;
}

const QString &RadArrIndexerField::getSelectOptionsProviderAction() const
{
    return selectOptionsProviderAction;
}

void RadArrIndexerField::setSelectOptionsProviderAction(const QString &newSelectOptionsProviderAction)
{
    selectOptionsProviderAction = newSelectOptionsProviderAction;
}

const QString &RadArrIndexerField::getSection() const
{
    return section;
}

void RadArrIndexerField::setSection(const QString &newSection)
{
    section = newSection;
}

const QString &RadArrIndexerField::getHidden() const
{
    return hidden;
}

void RadArrIndexerField::setHidden(const QString &newHidden)
{
    hidden = newHidden;
}

const QString &RadArrIndexerField::getPrivacy() const
{
    return privacy;
}

void RadArrIndexerField::setPrivacy(const QString &newPrivacy)
{
    privacy = newPrivacy;
}

const QString &RadArrIndexerField::getPlaceholder() const
{
    return placeholder;
}

void RadArrIndexerField::setPlaceholder(const QString &newPlaceholder)
{
    placeholder = newPlaceholder;
}

bool RadArrIndexerField::getIsFloat() const
{
    return isFloat;
}

void RadArrIndexerField::setIsFloat(bool newIsFloat)
{
    isFloat = newIsFloat;
}
