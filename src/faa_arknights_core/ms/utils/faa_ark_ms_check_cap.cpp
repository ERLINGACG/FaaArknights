//
// Created by HP on 2026/12/6.
//
#include "faa_arknights_core/ms/faa_ark_ms_utils.h"
using faa::cloud::net_work::FaaCloudProtocol;


bool faa::arknights::ms::utils::check_and_cap_init(FaaArknightsMs* cloud_ms)
{
    if (!cloud_ms){
        return false;
    }
    auto& cap = cloud_ms->getWgc();
    if (!cap.isRunning()){
        if (!cap.init(cloud_ms->getLogger(),"明日方舟")) {
            return false;
        }
    }
    return true;
}
