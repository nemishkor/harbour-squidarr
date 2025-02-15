#ifndef RADARRINDEXERFIELD_H
#define RADARRINDEXERFIELD_H

#include <QString>

#include "src/models/radarrindexerfieldselectoptions.h"

class RadArrIndexerField
{
public:
    RadArrIndexerField();

    int getOrder() const;
    void setOrder(int newOrder);

    const QString &getName() const;
    void setName(const QString &newName);

    const QString &getLabel() const;
    void setLabel(const QString &newLabel);

    const QString &getUnit() const;
    void setUnit(const QString &newUnit);

    const QString &getHelpText() const;
    void setHelpText(const QString &newHelpText);

    const QString &getHelpTextWarning() const;
    void setHelpTextWarning(const QString &newHelpTextWarning);

    const QString &getHelpLink() const;
    void setHelpLink(const QString &newHelpLink);

    const QString &getValue() const;
    void setValue(const QString &newValue);

    const QString &getType() const;
    void setType(const QString &newType);

    bool getAdvanced() const;
    void setAdvanced(bool newAdvanced);

    RadArrIndexerFieldSelectOptions *getSelectOptions() const;
    void setSelectOptions(RadArrIndexerFieldSelectOptions *newSelectOptions);

    const QString &getSelectOptionsProviderAction() const;
    void setSelectOptionsProviderAction(const QString &newSelectOptionsProviderAction);

    const QString &getSection() const;
    void setSection(const QString &newSection);

    const QString &getHidden() const;
    void setHidden(const QString &newHidden);

    const QString &getPrivacy() const;
    void setPrivacy(const QString &newPrivacy);

    const QString &getPlaceholder() const;
    void setPlaceholder(const QString &newPlaceholder);

    bool getIsFloat() const;
    void setIsFloat(bool newIsFloat);

private:
    int order;
    QString name;
    QString label;
    QString unit;
    QString helpText;
    QString helpTextWarning;
    QString helpLink;
    QString value;
    QString type;
    bool advanced;
    RadArrIndexerFieldSelectOptions *selectOptions;
    QString selectOptionsProviderAction;
    QString section;
    QString hidden;
    QString privacy;
    QString placeholder;
    bool isFloat;

};

#endif // RADARRINDEXERFIELD_H
