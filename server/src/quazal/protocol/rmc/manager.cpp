#include "manager.h"
#include <stdexcept>

namespace Quazal::Protocol::RMC {

void ServiceManager::RegisterService(uint16_t protocolId, std::unique_ptr<RMCService> service) 
{
    if (!service) {
        return;
    }

    servicesById_[protocolId] = std::move(service);
}

std::vector<uint8_t> ServiceManager::CallService(uint16_t protocolId, const std::vector<uint8_t>& payload) 
{
    auto it = servicesById_.find(protocolId);

    if (it == servicesById_.end()) {
        // TODO abort response with UnknownProtocol error
        return {};
    }

    std::vector<uint8_t> payloadCopy = payload;
    return it->second->Call(payloadCopy);
}

} // namespace Quazal::Protocol::RMC