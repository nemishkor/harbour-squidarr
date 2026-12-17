#ifndef RADARRLOADINDEXERCOMMAND_H
#define RADARRLOADINDEXERCOMMAND_H

#include "command.h"
#include "src/api.h"
#include "src/models/radarrindexer.h"

class RadArrLoadIndexersCommand : public Command
{
    Q_PROPERTY(RadArrIndexer * model READ getModel CONSTANT)

public:
    void setup(Api *api)
    {
        this->api = api;
        connect(api, &Api::getIndexerDone, this, &RadArrLoadIndexersCommand::done);
    }

    void start() override
    {
        api->getIndexer(model->getId());
    }

    RadArrIndexer *getModel() const {
        return model;
    }

private:
    Api *api;
    RadArrIndexer *model;

private slots:
    void done(QByteArray &data)
    {
        model->fill(QJsonDocument::fromJson(data).object());
    }
};

#endif // RADARRLOADINDEXERCOMMAND_H
