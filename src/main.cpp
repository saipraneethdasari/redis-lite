#include "server/TcpServer.h"

int main()
{
    TcpServer server(8);

    server.start();

    return 0;
}

/*#include "parser/Command.h"
#include "persistence/AofWriter.h"

#include <iostream>

int main()
{
    AofWriter writer("appendonly.aof");

    Command setCommand;

    setCommand.type = CommandType::SET;
    setCommand.key = "name";
    setCommand.value = "Alice";

    writer.append(setCommand);

    Command ttlCommand;

    ttlCommand.type = CommandType::SET;
    ttlCommand.key = "session";
    ttlCommand.value = "abc123";
    ttlCommand.ttlSeconds = 30;

    writer.append(ttlCommand);

    Command delCommand;

    delCommand.type = CommandType::DEL;
    delCommand.key = "name";

    writer.append(delCommand);

    std::cout << "AOF written\n";

    return 0;
}*/
