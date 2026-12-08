//
// Created by HP on 2026/12/4.
//
#include "faa_arknights_core/ms/faa_ark_ms_utils.h"
using faa::cloud::net_work::FaaCloudProtocol;
void faa::arknights::ms::utils::sync_send(cloud::ms::FaaCloudBaseMs* cloud_ms,FaaCloudProtocol& protocol, std::function<void()> func) {
    if (!cloud_ms){
       return;
    };
    func();
    auto* logger                      = cloud_ms->getLogger();
    auto& network = cloud_ms->getNetwork();
    auto [host, port] = protocol.getRbHost();
    if (host.empty() || port == 0) {
        if (logger) logger->error("host or port is empty");
        return;
    }
    if (!network->sendMessage(host, port, protocol)){
       if (logger) logger->error("send message failed");
    }
}