#include <arpa/inet.h>

#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include <sys/socket.h>
#include <unistd.h>

constexpr const char* SERVER_IP = "127.0.0.1";
constexpr int SERVER_PORT = 6379;

bool sendCommand(
    int fd,
    const std::string& command)
{
    const ssize_t sent =
        send(
            fd,
            command.data(),
            command.size(),
            0);

    if (sent !=
        static_cast<ssize_t>(command.size()))
    {
        return false;
    }

    char buffer[128];

    const ssize_t received =
        recv(
            fd,
            buffer,
            sizeof(buffer),
            0);

    return received > 0;
}

void worker(
    int clientId,
    int operations)
{
    int fd =
        socket(
            AF_INET,
            SOCK_STREAM,
            0);

    if (fd < 0)
    {
        std::cerr
            << "Failed to create socket\n";
        return;
    }

    sockaddr_in serverAddr{};

    serverAddr.sin_family =
        AF_INET;

    serverAddr.sin_port =
        htons(SERVER_PORT);

    inet_pton(
        AF_INET,
        SERVER_IP,
        &serverAddr.sin_addr);

    if (connect(
            fd,
            reinterpret_cast<sockaddr*>(
                &serverAddr),
            sizeof(serverAddr)) < 0)
    {
        std::cerr
            << "Failed to connect\n";

        close(fd);
        return;
    }

    for (int i = 0;
         i < operations;
         ++i)
    {
        const int operation =
            i % 10;

        std::string command;

        if (operation < 4)
        {
            // 40% SET
            command =
                "SET key" +
                std::to_string(clientId) +
                " value\n";
        }
        else if (operation < 9)
        {
            // 50% GET
            command =
                "GET key" +
                std::to_string(clientId) +
                "\n";
        }
        else
        {
            // 10% DEL
            command =
                "DEL key" +
                std::to_string(clientId) +
                "\n";
        }

        if (!sendCommand(fd, command))
        {
            break;
        }
    }

    close(fd);
}

int main(int argc, char* argv[])
{
    const int clientCount =
        argc > 1
            ? std::stoi(argv[1])
            : 4;

    const int operationsPerClient =
        argc > 2
            ? std::stoi(argv[2])
            : 10000;

    const auto start =
        std::chrono::steady_clock::now();

    std::vector<std::thread> clients;

    clients.reserve(clientCount);

    for (int i = 0;
         i < clientCount;
         ++i)
    {
        clients.emplace_back(
            worker,
            i,
            operationsPerClient);
    }

    for (auto& client : clients)
    {
        client.join();
    }

    const auto end =
        std::chrono::steady_clock::now();

    const double elapsed =
        std::chrono::duration<double>(
            end - start)
            .count();

    const long totalOperations =
        static_cast<long>(clientCount) *
        operationsPerClient;

    const double throughput =
        totalOperations / elapsed;

    std::cout
        << "\n========== Benchmark ==========\n"
        << "Clients:           "
        << clientCount
        << "\n"
        << "Operations/client: "
        << operationsPerClient
        << "\n"
        << "Total operations:  "
        << totalOperations
        << "\n"
        << "Workload:          "
        << "40% SET / 50% GET / 10% DEL\n"
        << "Elapsed time:      "
        << elapsed
        << " sec\n"
        << "Throughput:        "
        << throughput
        << " ops/sec\n"
        << "================================\n";

    return 0;
}