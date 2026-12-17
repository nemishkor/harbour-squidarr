#include "commandrunner.h"

CommandRunner::CommandRunner(Api *api, QObject *parent) :
    QObject(parent),
    api(api)
{

}
