#ifndef ARRTYPE_H
#define ARRTYPE_H

#include <QObject>

class ArrType : public QObject
{
    Q_OBJECT

public:
    explicit ArrType(QObject *parent = nullptr);
    ArrType(const ArrType&);
    enum Type {
        RAD_ARR = 0,
        SON_ARR = 1,
        LID_ARR = 2,
        READ_ARR = 3,
        WHISP_ARR = 4,
        PROWL_APP = 5,
    };
    Q_ENUMS(Type)
    const Type &getType() const;
    void setType(const Type &newType);

signals:
    void typeChanged();

private:
    Type type;
    Q_PROPERTY(Type type READ getType WRITE setType NOTIFY typeChanged)
};

#endif // ARRTYPE_H
