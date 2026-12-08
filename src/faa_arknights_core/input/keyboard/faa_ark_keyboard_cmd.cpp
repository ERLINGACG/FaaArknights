//
// Created by HP on 2026/11/30.
//

#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/input/faa_ark_keyboard_input.h"
#include "faa_arknights_core/input/faa_ark_keyboard_names.h"
using faa::arknights::input::keyboard::FaaArknightsKeyboard;

void FaaArknightsKeyboard::addKeyBoardCmd(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    cloud_ms->addCmd(kFaaArknightsKbResetCmd,[this, cloud_ms](const std::string& line) {
        auto* logger = cloud_ms->getLogger();
         if (!this->init("明日方舟")) {
             logger->warn("Reset mouse failed");
         }else {
             logger->info("Reset mouse success");
         }
    });
    cloud_ms->addCmd(kFaaArknightsKbActiveCmd,[this, cloud_ms](const std::string& line) {
            auto* logger = cloud_ms->getLogger();
            logger->info("Active keyboard");
            this->active();
    });
}


