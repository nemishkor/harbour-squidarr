#ifndef RADARRINDEXERFIELDSELECTOPTION_H
#define RADARRINDEXERFIELDSELECTOPTION_H

#include <QString>

class RadArrIndexerFieldSelectOption
{
public:
    RadArrIndexerFieldSelectOption();

    int getValue() const;
    void setValue(int newValue);

    const QString &getName() const;
    void setName(const QString &newName);

    int getOrder() const;
    void setOrder(int newOrder);

    const QString &getHint() const;
    void setHint(const QString &newHint);

    bool getDividerAfter() const;
    void setDividerAfter(bool newDividerAfter);

private:
    int value;
    QString name;
    int order;
    QString hint;
    bool dividerAfter;

};

#endif // RADARRINDEXERFIELDSELECTOPTION_H
