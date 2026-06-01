#include "server.h"
#include "logger.hpp"

#include "quazal/protocol/packet.h"
#include "quazal/core/handler.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Quazal
{
    namespace
    {
        std::string lastWsaErrorText()
        {
            return "WinSock error: " + std::to_string(WSAGetLastError());
        }

        void logWsaError(std::string_view category, std::string_view action)
        {
            logger::write(category, std::string(action) + ": " + lastWsaErrorText());
        }
    }

    Server::Server(std::string serviceName, std::string ipAddress, uint16_t port)
        : serviceName(std::move(serviceName))
        , ipAddress(std::move(ipAddress))
        , port(port)
    {
        auto hc = std::thread::hardware_concurrency();
        workerCount = (hc == 0) ? 4 : hc;

        logger::write(
            "SERVER",
            "created service='" + this->serviceName +
            "' ip='" + this->ipAddress +
            "' port=" + std::to_string(this->port) +
            " workers=" + std::to_string(workerCount)
        );
    }

    Server::~Server()
    {
        stop();
    }

    void Server::listen(SOCKET serverSocket)
    {
        //logger::write("SERVER", "listen thread started");

        constexpr int bufferSize = 2048;
        std::vector<uint8_t> buffer(bufferSize);

        while (isRunning.load(std::memory_order_acquire))
        {
            sockaddr_in client{};
            int clientLen = sizeof(client);

            int received = recvfrom(
                serverSocket,
                reinterpret_cast<char*>(buffer.data()),
                static_cast<int>(buffer.size()),
                0,
                reinterpret_cast<sockaddr*>(&client),
                &clientLen
            );

            if (received == SOCKET_ERROR)
            {
                if (!isRunning.load(std::memory_order_acquire))
                    break;

                int err = WSAGetLastError();

                if (err == WSAEINTR || err == WSAENOTSOCK || err == WSAESHUTDOWN)
                {
                    logger::write("SERVER", "listen thread stopped by socket shutdown");
                    break;
                }

                logger::write("ERROR", "recvfrom failed: " + lastWsaErrorText());
                continue;
            }

            if (received <= 0)
                continue;

            QueuedPacket packet;
            packet.data.assign(buffer.begin(), buffer.begin() + received);
            packet.client = client;

            {
                std::lock_guard<std::mutex> lock(mtx);
                packetQueue.emplace_back(std::move(packet));
            }

            cv.notify_one();

            logger::write(
                "NET",
                "packet received: " + std::to_string(received) + " bytes"
            );
        }

        logger::write("SERVER", "listen thread exited");
    }

    void Server::worker(SOCKET)
    {
        //logger::write("SERVER", "worker thread started");

        while (true)
        {
            QueuedPacket packet;

            {
                std::unique_lock<std::mutex> lock(mtx);
                cv.wait(lock, [this]
                {
                    return !isRunning.load(std::memory_order_acquire) || !packetQueue.empty();
                });

                if (!isRunning.load(std::memory_order_acquire) && packetQueue.empty())
                    break;

                packet = std::move(packetQueue.front());
                packetQueue.pop_front();
            }

            logger::write(
                "WORKER",
                "processing packet: " + std::to_string(packet.data.size()) + " bytes"
            );

            try
            {
                Protocol::QPacket qPacket(packet.data);

                logger::write("WORKER", "Parsed QPacket!\n");

                auto response = Quazal::Handler::Handle(qPacket);
            }
            catch (const std::exception& e)
            {
                logger::write("ERROR", std::string("Failed to parse incoming packet: ") + e.what());
            }
            catch (...)
            {
                logger::write("ERROR", "Unknown error occurred while parsing packet.");
            }

            (void)packet;
        }

        logger::write("SERVER", "worker thread exited");
    }

    void Server::serve()
    {
        if (isRunning.load(std::memory_order_acquire))
        {
            logger::write("SERVER", "serve() called but server is already running");
            return;
        }

        logger::write("SERVER", "starting server");

        serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (serverSocket == INVALID_SOCKET)
        {
            logWsaError("ERROR", "socket() failed");
            throw std::runtime_error("socket() failed: " + lastWsaErrorText());
        }

        int reuse = 1;
        if (setsockopt(
                serverSocket,
                SOL_SOCKET,
                SO_REUSEADDR,
                reinterpret_cast<const char*>(&reuse),
                sizeof(reuse)) == SOCKET_ERROR)
        {
            logWsaError("ERROR", "setsockopt(SO_REUSEADDR) failed");
        }

        sockaddr_in local{};
        local.sin_family = AF_INET;
        local.sin_port = htons(this->port);

        if (this->ipAddress.empty() || this->ipAddress == "0.0.0.0")
        {
            local.sin_addr.s_addr = INADDR_ANY;
        }
        else
        {
            if (inet_pton(AF_INET, this->ipAddress.c_str(), &local.sin_addr) != 1)
            {
                logger::write("ERROR", "inet_pton() failed for ip=" + this->ipAddress);
                closesocket(serverSocket);
                serverSocket = INVALID_SOCKET;
                throw std::runtime_error("inet_pton() failed: " + this->ipAddress);
            }
        }

        if (bind(serverSocket, reinterpret_cast<sockaddr*>(&local), sizeof(local)) == SOCKET_ERROR)
        {
            std::string err = "bind() failed: " + lastWsaErrorText();
            logger::write("ERROR", err);
            closesocket(serverSocket);
            serverSocket = INVALID_SOCKET;
            throw std::runtime_error(err);
        }

        isRunning.store(true, std::memory_order_release);

        logger::write(
            "SERVER",
            "bound to " + this->ipAddress + ":" + std::to_string(this->port)
        );

        listenThread = std::thread(&Server::listen, this, serverSocket);

        workerThreads.clear();
        workerThreads.reserve(workerCount);

        for (std::size_t i = 0; i < workerCount; ++i)
            workerThreads.emplace_back(&Server::worker, this, serverSocket);

        listenThread.detach();

        logger::write("SERVER", "server started");
    }

    void Server::stop()
    {
        bool expected = true;
        if (!isRunning.compare_exchange_strong(expected, false))
        {
            logger::write("SERVER", "stop() called but server is not running");
            return;
        }

        logger::write("SERVER", "stopping server");

        cv.notify_all();

        if (serverSocket != INVALID_SOCKET)
        {
            shutdown(serverSocket, SD_BOTH);
            closesocket(serverSocket);
            serverSocket = INVALID_SOCKET;
            logger::write("SERVER", "socket closed");
        }

        for (auto& t : workerThreads)
        {
            if (t.joinable())
                t.join();
        }

        workerThreads.clear();

        logger::write("SERVER", "server stopped");
    }
}