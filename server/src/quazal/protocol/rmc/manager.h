#pragma once

#include <vector>
#include <unordered_map>
#include <string>
#include <memory>

namespace Quazal::Protocol::RMC
{
    /*
        RMCService - central trait for all RMC services that will be implemented
        It have single virtual function - Call() that accepts request payload
        After this, it must have switch(case) with all other functions
        
        For example: Call() -> LoginExResponse()
    */
    class RMCService
    {
    public:
        virtual ~RMCService() = default;
        virtual std::vector<uint8_t> Call(std::vector<uint8_t>& payload) = 0;
    };

    class ServiceManager
    {
    public:
        void RegisterService(uint16_t protocolId, std::unique_ptr<RMCService> service);

        std::vector<uint8_t> CallService(uint16_t protocolId, const std::vector<uint8_t>& payload);
    private:
        std::unordered_map<uint16_t, std::unique_ptr<RMCService>> servicesById_;
    };
}