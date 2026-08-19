#include "CommandParser.h"

#include <sstream>
#include <utility>
#include <vector>

Command CommandParser::parse(const std::string& input) const
{
    Command command;

    std::string trimmed = trim(input);

    if (trimmed.empty())
    {
        return command;
    }

    std::istringstream stream(trimmed);

    std::string commandName;

    stream >> commandName;

  
if (commandName == "SET")
{
    command.type = CommandType::SET;

    if (!(stream >> command.key))
    {
        command.type = CommandType::UNKNOWN;
        return command;
    }

    if (!(stream >> command.value))
    {
        command.type = CommandType::UNKNOWN;
        return command;
    }

    std::string option;

    if (!(stream >> option))
    {
        // Normal:
        // SET key value
        return command;
    }

    if (option == "EX")
    {
        long long seconds = 0;

        if (!(stream >> seconds) || seconds <= 0)
        {
            command.type = CommandType::UNKNOWN;
            return command;
        }

        command.ttlSeconds = seconds;

        return command;
    }

    if (option == "EXAT")
    {
        long long timestamp = 0;

        if (!(stream >> timestamp) || timestamp <= 0)
        {
            command.type = CommandType::UNKNOWN;
            return command;
        }

        command.expireAtMillis = timestamp;

        return command;
    }

    command.type = CommandType::UNKNOWN;

    return command;
}

    if (commandName == "GET")
    {
        command.type = CommandType::GET;

        if (!(stream >> command.key))
        {
            command.type = CommandType::UNKNOWN;
        }

        return command;
    }

    if (commandName == "DEL")
    {
        command.type = CommandType::DEL;

        if (!(stream >> command.key))
        {
            command.type = CommandType::UNKNOWN;
        }

        return command;
    }

    if (commandName == "TTL")
{
    command.type = CommandType::TTL;

    if (!(stream >> command.key))
    {
        command.type = CommandType::UNKNOWN;
    }

    return command;
}

    if (commandName == "STATS")
    {
        command.type = CommandType::STATS;

        return command;
    }

    command.type = CommandType::UNKNOWN;

    return command;
}

std::string CommandParser::trim(const std::string& input)
{
    const std::string whitespace = " \t\r\n";

    const std::size_t start =
        input.find_first_not_of(whitespace);

    if (start == std::string::npos)
    {
        return {};
    }

    const std::size_t end =
        input.find_last_not_of(whitespace);

    return input.substr(
        start,
        end - start + 1);
}