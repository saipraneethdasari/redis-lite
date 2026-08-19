#pragma once

#include <optional>
#include <string>
#include <vector>

enum class CommandType
{
    SET,
    GET,
    DEL,
    TTL,
    STATS,
    UNKNOWN
};

struct Command
{
    CommandType type = CommandType::UNKNOWN;

    std::string key;

    std::string value;

    std::vector<std::string> arguments;

    // Used by the client protocol:
    // SET key value EX seconds
    std::optional<long long> ttlSeconds;

    // Used by persistence:
    // SET key value EXAT unix_milliseconds
    std::optional<long long> expireAtMillis;
};