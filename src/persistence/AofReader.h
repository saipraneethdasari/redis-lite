#pragma once

#include "../parser/Command.h"

#include <functional>
#include <string>

class AofReader
{
public:

    explicit AofReader(
        const std::string& filePath);

    bool replay(
        const std::function<bool(const Command&)>& handler);

private:

    std::string filePath_;
};