#pragma once

#include "../parser/Command.h"

#include <fstream>
#include <mutex>
#include <string>

class AofWriter
{
public:

    explicit AofWriter(
        const std::string& filePath);

    ~AofWriter();

    AofWriter(const AofWriter&) = delete;
    AofWriter& operator=(const AofWriter&) = delete;

    bool append(const Command& command);

private:

    std::string serialize(
        const Command& command) const;

private:

    std::ofstream file_;

    std::mutex mutex_;
};