//
// Created by HP on 2026/11/30.
//
#include "faa_arknights_core/cap/wgc/faa_ark_wgc.h"
#include "faa_arknights_core/cap/wgc/faa_ark_wgc_names.h"
using faa::arknights::cap::wgc::FaaArknightsWgc;
using faa::core::cap::wgc::FaaWindowCapture;


void FaaArknightsWgc::addWgcCmd(cloud::ms::FaaCloudBaseMs* cloud_ms) {

    cloud_ms->addCmd(kFaaArkWgcInitCmd,[this,cloud_ms](std::string) {
         auto logger = cloud_ms->getLogger();
         if (!this->init(logger,"明日方舟")) {
             if (logger) logger->info("init wgc error");
         }
    });

    cloud_ms->addCmd(kFaaArkWgcResetCmd,[this,cloud_ms](std::string) {
         const auto logger = cloud_ms->getLogger();
         if (!this->reset(logger,"明日方舟")) {
             if (logger) logger->info("reset wgc error");
         }
    });
}
