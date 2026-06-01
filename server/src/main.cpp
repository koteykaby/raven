#include <WinSock2.h>
#include <WS2tcpip.h>
#include <iostream>

#include "quazal/server.h"
#include "logger.hpp"

int main()
{
    logger::initialize();

    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        logger::write("WSA", "WSAStartup failed");
        return 1;
    }

    logger::write("SYSTEM", "WSA initialized");

    Quazal::Server server("grfs-auth", "0.0.0.0", 23001);

    try
    {
        server.serve();
    }
    catch (const std::exception& e)
    {
        logger::write("SERVER", std::string("crash: ") + e.what());
    }

    std::cin.get();

    server.stop();

    WSACleanup();

    logger::shutdown();
}