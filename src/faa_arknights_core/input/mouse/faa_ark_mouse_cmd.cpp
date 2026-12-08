//
// Created by HP on 2026/11/30.
//
#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/input/faa_ark_mouse_input.h"
#include "faa_arknights_core/input/faa_ark_mouse_names.h"
using faa::arknights::input::mouse::FaaArknightsMouse;

void FaaArknightsMouse::addMouseCmd(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    cloud_ms->addCmd(kFaaArknightsMouseResetCmd,[this, cloud_ms](const std::string& line) {
        auto* logger = cloud_ms->getLogger();
        if (!this->init("明日方舟")) {
            logger->warn("Reset mouse failed");
        }else {
            logger->info("Reset mouse success");
        }
    });
}
