#include "radarrindexerfieldselectoption.h"

RadArrIndexerFieldSelectOption::RadArrIndexerFieldSelectOption()
{

}

int RadArrIndexerFieldSelectOption::getValue() const
{
    return value;
}

void RadArrIndexerFieldSelectOption::setValue(int newValue)
{
    value = newValue;
}

const QString &RadArrIndexerFieldSelectOption::getName() const
{
    return name;
}

void RadArrIndexerFieldSelectOption::setName(const QString &newName)
{
    name = newName;
}

int RadArrIndexerFieldSelectOption::getOrder() const
{
    return order;
}

void RadArrIndexerFieldSelectOption::setOrder(int newOrder)
{
    order = newOrder;
}

const QString &RadArrIndexerFieldSelectOption::getHint() const
{
    return hint;
}

void RadArrIndexerFieldSelectOption::setHint(const QString &newHint)
{
    hint = newHint;
}

bool RadArrIndexerFieldSelectOption::getDividerAfter() const
{
    return dividerAfter;
}

void RadArrIndexerFieldSelectOption::setDividerAfter(bool newDividerAfter)
{
    dividerAfter = newDividerAfter;
}
