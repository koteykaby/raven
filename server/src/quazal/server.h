#pragma once

#include <WinSock2.h>
#include <WS2tcpip.h>

#include <vector>
#include <string>
#include <deque>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <thread>

namespace Quazal {
    class Server {
    public:
        struct QueuedPacket {
            std::vector<uint8_t> data;
            sockaddr_in client{};
        };

        Server(std::string serviceName, std::string ipAddress, uint16_t port);
        ~Server();

        void listen(SOCKET serverSocket);
        void worker(SOCKET serverSocket);

        void serve();
        void stop();

    private:
        SOCKET serverSocket{ INVALID_SOCKET };
        std::atomic_bool isRunning{ false };

        std::string serviceName;
        std::string ipAddress;
        uint16_t port{};

        std::mutex mtx;
        std::condition_variable cv;
        std::deque<QueuedPacket> packetQueue;

        std::thread listenThread;
        std::vector<std::thread> workerThreads;
        std::size_t workerCount{ 0 };
    };
}