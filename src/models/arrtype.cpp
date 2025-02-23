#include "arrtype.h"

ArrType::ArrType(QObject *parent) : QObject(parent)
{

}

ArrType::ArrType(const ArrType &arrType): type(arrType.type)
{

}

const ArrType::Type &ArrType::getType() const
{
    return type;
}

void ArrType::setType(const Type &newType)
{
    if (type == newType)
        return;
    type = newType;
    emit typeChanged();
}
