#ifndef COMMANDRUNNER_H
#define COMMANDRUNNER_H

#include <QObject>

#include "src/commands/radarrloadindexercommand.h"

class CommandRunner : public QObject
{
    Q_OBJECT
public:
    explicit CommandRunner(Api *api, QObject *parent = nullptr);

    Q_INVOKABLE void run(RadArrLoadIndexersCommand *command) {
        command->setup(api);
        command->start();
    }

private:
    Api *api;
};

#endif // COMMANDRUNNER_H
