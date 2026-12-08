//
// Created by HP on 2026/11/22.
//
#include "faa_arknights_core/ms/faa_arknights_ms.h"

using faa::arknights::ms::FaaArknightsMs;

FaaArknightsMs::FaaArknightsMs() {
    this->addAllCmd();
    this->addAllOper();

    this->lua.setTimeout(50000);
    this->lua.addBindLuaFunc(this);
    this->wgc.setBuffer(
        this->rbuf.getBuffer()
    );

}

void FaaArknightsMs::setConfig(const nlohmann::json& config)
{
    FaaCloudBaseMs::setConfig(config);
    this->lua.setConfig(this);
    this->mouse.setConfig(config);
    this->temp_res.setConfig(config,this->getLogger());

}

bool FaaArknightsMs::start() {
    this->addAllThread();
    return FaaCloudBaseMs::start();
}

void FaaArknightsMs::addAllThread() {
     this->lua. addLuaWorkerThread (this);
     this->rbuf.addBufShowThread(this);
     this->wgc. addWgcThread(this);

}

void FaaArknightsMs::addAllCmd() {

}

void FaaArknightsMs::addAllOper() {
;
}


