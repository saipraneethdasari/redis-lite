#include "AofWriter.h"

#include <stdexcept>
#include <utility>

AofWriter::AofWriter(
    const std::string& filePath)
{
    file_.open(
        filePath,
        std::ios::out |
        std::ios::app);

    if (!file_.is_open())
    {
        throw std::runtime_error(
            "Failed to open AOF file: " +
            filePath);
    }
}

AofWriter::~AofWriter()
{
    std::lock_guard<std::mutex> lock(mutex_);

    if (file_.is_open())
    {
        file_.flush();
        file_.close();
    }
}

bool AofWriter::append(
    const Command& command)
{
    const std::string serialized =
        serialize(command);

    std::lock_guard<std::mutex> lock(mutex_);

    if (!file_.is_open())
    {
        return false;
    }

    file_ << serialized << '\n';

    if (!file_)
    {
        return false;
    }

    file_.flush();

    return true;
}

std::string AofWriter::serialize(
    const Command& command) const
{
    switch (command.type)
    {
       case CommandType::SET:
{
    std::string result =
        "SET " +
        command.key +
        " " +
        command.value;

    if (command.expireAtMillis)
    {
        result +=
            " EXAT " +
            std::to_string(
                *command.expireAtMillis);
    }

    return result;
}

        case CommandType::DEL:
        {
            return "DEL " + command.key;
        }

        default:
            return {};
    }
}