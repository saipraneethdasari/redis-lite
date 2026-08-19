#include "Connection.h"

#include "../common/Config.h"

#include <sys/socket.h>

#include <chrono>
#include <string>
#include <utility>

namespace
{

class ConnectionGuard
{
public:

    explicit ConnectionGuard(
        Metrics& metrics)
        : metrics_(metrics)
    {
        metrics_.connectionOpened();
    }

    ~ConnectionGuard()
    {
        metrics_.connectionClosed();
    }

private:

    Metrics& metrics_;
};

}

Connection::Connection(
    Socket clientSocket,
    KVStore& store,
    Metrics& metrics)
    : socket_(std::move(clientSocket)),
      store_(store),
      metrics_(metrics)
{
}

bool Connection::receiveData()
{
    char buffer[Config::BUFFER_SIZE];

    const ssize_t bytesReceived =
        recv(
            socket_.fd(),
            buffer,
            sizeof(buffer),
            0);

    if (bytesReceived <= 0)
    {
        return false;
    }

    receiveBuffer_.append(
        buffer,
        static_cast<std::size_t>(
            bytesReceived));

    return true;
}

bool Connection::sendResponse(
    const std::string& response)
{
    std::size_t totalSent = 0;

    while (totalSent < response.size())
    {
        const ssize_t bytesSent =
            ::send(
                socket_.fd(),
                response.data() + totalSent,
                response.size() - totalSent,
                0);

        if (bytesSent <= 0)
        {
            return false;
        }

        totalSent +=
            static_cast<std::size_t>(
                bytesSent);
    }

    return true;
}

bool Connection::processCommand(
    const std::string& line)
{
    Command command =
        parser_.parse(line);

    switch (command.type)
    {
        case CommandType::SET:
        {
            metrics_.recordSet();

            bool success = false;

            if (command.ttlSeconds)
            {
                success = store_.set(
                    command.key,
                    command.value,
                    std::chrono::seconds(
                        *command.ttlSeconds));
            }
            else
            {
                success = store_.set(
                    command.key,
                    command.value);
            }

            return sendResponse(
                success
                    ? "OK\n"
                    : "ERROR\n");
        }

        case CommandType::GET:
        {
            metrics_.recordGet();

            auto value =
                store_.get(command.key);

            if (!value)
            {
                metrics_.recordGetMiss();

                return sendResponse(
                    "(nil)\n");
            }

            metrics_.recordGetHit();

            return sendResponse(
                *value + "\n");
        }

        case CommandType::DEL:
        {
            metrics_.recordDel();

            const bool deleted =
                store_.del(command.key);

            return sendResponse(
                deleted
                    ? "1\n"
                    : "0\n");
        }

        case CommandType::TTL:
        {
            auto remaining =
                store_.ttl(command.key);

            if (!remaining)
            {
                return sendResponse(
                    "-2\n");
            }

            return sendResponse(
                std::to_string(
                    *remaining) +
                "\n");
        }

        case CommandType::STATS:
{
    return sendResponse(
        metrics_.stats());
}

        case CommandType::UNKNOWN:
        default:
        {
            return sendResponse(
                "ERROR invalid command\n");
        }
    }
}

void Connection::handle()
{
    ConnectionGuard guard(metrics_);

    while (true)
    {
        if (!receiveData())
        {
            break;
        }

        std::size_t newlinePos;

        while ((newlinePos =
                    receiveBuffer_.find('\n'))
               != std::string::npos)
        {
            std::string line =
                receiveBuffer_.substr(
                    0,
                    newlinePos);

            receiveBuffer_.erase(
                0,
                newlinePos + 1);

            if (line.empty())
            {
                continue;
            }

            const auto start =
                std::chrono::steady_clock::now();

            if (!processCommand(line))
            {
                return;
            }

            const auto end =
                std::chrono::steady_clock::now();

            metrics_.recordLatency(
                std::chrono::duration_cast<
                    std::chrono::nanoseconds>(
                        end - start));
        }
    }
}