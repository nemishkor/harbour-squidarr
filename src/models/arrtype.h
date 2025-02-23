#ifndef ARRTYPE_H
#define ARRTYPE_H

#include <QObject>

class ArrType : public QObject
{
    Q_OBJECT

public:
    ArrType(QObject *parent = nullptr);
    enum Type {
        RAD_ARR = 0,
        SON_ARR = 1,
        LID_ARR = 2,
        READ_ARR = 3,
        WHISP_ARR = 4,
        PROWL_APP = 5,
    };
    Q_ENUMS(Type)
};

#endif // ARRTYPE_H
