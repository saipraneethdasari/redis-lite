#include "AofReader.h"

#include "../parser/CommandParser.h"

#include <fstream>

AofReader::AofReader(
    const std::string& filePath)
    : filePath_(filePath)
{
}

bool AofReader::replay(
    const std::function<bool(const Command&)>& handler)
{
    std::ifstream file(filePath_);

    if (!file.is_open())
    {
        // No AOF means this is a fresh database.
        return true;
    }

    CommandParser parser;

    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        Command command =
            parser.parse(line);

        if (command.type == CommandType::UNKNOWN)
        {
            return false;
        }

        if (!handler(command))
        {
            return false;
        }
    }

    return true;
}