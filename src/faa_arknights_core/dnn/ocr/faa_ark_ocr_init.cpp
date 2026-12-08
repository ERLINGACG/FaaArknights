//
// Created by HP on 2026/11/30.
//
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
#include "faa_arknights_core/ms/faa_arknights_ms.h"
using faa::arknights::dnn::ocr::FaaArknightsDetOcrDnn;
using faa::core::fdnn::model::ocr::FaaOcrDetModel;
using faa::core::fdnn::model::ocr::FaaOcrRecModel;
using faa::arknights::dnn::ocr::FaaArknightsOcr;
using faa::arknights::ms::FaaArknightsMs;



bool FaaArknightsOcr::init(common::ilogger::FaaIlogger* logger, const nlohmann::json& config_json) {

    const auto config = config_json.value("ocr",nlohmann::json::object());
    const auto det    = config.value("det",nlohmann::json::object());
    const auto rec    = config.value("rec",nlohmann::json::object());

    auto det_isInit = false;
    {
        std::lock_guard lock(this->det_dnn.first);
        this->det_dnn.second.init(logger,det);
        det_isInit = det_dnn.second.isInit();
    }
    auto rec_isInit = false;
    {
        std::lock_guard lock(this->rec_dnn.first);
        this->rec_dnn.second.init(logger,rec);
        rec_isInit = rec_dnn.second.isInit();
    }

    return det_isInit && rec_isInit;
}

bool FaaArknightsOcr::isInit()
{
    auto det_isInit = false;
    {
        std::lock_guard lock(this->det_dnn.first);
        det_isInit = det_dnn.second.isInit();
    }
    auto rec_isInit = false;
    {
        std::lock_guard lock(this->rec_dnn.first);
        rec_isInit = rec_dnn.second.isInit();
    }
    return det_isInit && rec_isInit;
}


bool FaaArknightsOcr::reset() {

    auto det_isRelease = false;
    {
        std::lock_guard lock(this->det_dnn.first);
        det_isRelease = this->det_dnn.second.reset();
    }
    auto rec_isRelease = false;
    {
        std::lock_guard lock(this->rec_dnn.first);
        rec_isRelease = this->rec_dnn.second.reset();
    }

    return det_isRelease && rec_isRelease;
}


FaaArknightsOcr::FaaArknightsOcr(FaaArknightsMs* cloud_ms) {
    this->addArkOcrCmd    (cloud_ms);
    this->addArkOcrOper(cloud_ms);;
}
