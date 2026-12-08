//
// Created by HP on 2026/11/30.
//
#include "faa_arknights_core/cap/wgc/faa_ark_wgc.h"
#include "faa_arknights_core/cap/wgc/faa_ark_wgc_names.h"
using faa::arknights::cap::wgc::FaaArknightsWgc;

void FaaArknightsWgc::addWgcThread(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    cloud_ms->addThread(kFaaArkWgcThread,std::thread([this,cloud_ms] ()
        {
              while (true) {
                   if (!cloud_ms->isRunning()) {
                       break;
                   }
                   if (!push()){
                       std::this_thread::sleep_for(std::chrono::milliseconds(1));
                   }

              }
         })
    );
}
