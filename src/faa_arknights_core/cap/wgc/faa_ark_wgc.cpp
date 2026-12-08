//
// Created by HP on 2026/11/30.
//
#include "faa_arknights_core/cap/wgc/faa_ark_wgc.h"
using faa::arknights::cap::wgc::FaaArknightsWgc;
using faa::core::cap::wgc::FaaWindowCapture;

FaaArknightsWgc::FaaArknightsWgc(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    this->addWgcCmd(cloud_ms);
    this->addWgcOper(cloud_ms);
}

void FaaArknightsWgc::setBuffer(std::shared_ptr<core::resources::FaaMatRingBuffer>& buffer){
    this->buffer = buffer;
}

bool FaaArknightsWgc::init(common::ilogger::FaaIlogger* logger,const std::string& target) {
    std::lock_guard lock(mutex);
    cap_str =std::make_unique<FaaWindowCapture>(target,logger);
    if (!cap_str->open(logger)){
        this->state = WgcCapState::WAIT;
        return false;
    }
    this->state = WgcCapState::READY;
    logger->info("Wgc init success");
    return true;
}

bool FaaArknightsWgc::reset(common::ilogger::FaaIlogger* logger,const std::string& target) {

    {
        std::lock_guard lock(mutex);
        this->state = WgcCapState::WAIT;
        if (cap_str) {
            cap_str->close();
        }
        cap_str.reset();
        logger->info("Wgc reset success");
    }
    return this->init(logger,target);
}

bool FaaArknightsWgc::push() {
    std::lock_guard lock(mutex);
    if (this->state != WgcCapState::READY){
        return false;
    }
    auto mat = core::frame::FaaMat();
    if (cap_str) {
        *cap_str >> mat;
    }
    if (mat.empty()) {
        return false;
    }
    this->buffer->push(std::move(mat));
    return true;
}


