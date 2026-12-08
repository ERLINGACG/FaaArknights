//
// Created by HP on 2026/11/24.
//
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
using faa::arknights::dnn::ocr::FaaArknightsDetOcrDnn;
using faa::core::fdnn::model::ocr::FaaOcrDetModel;
using faa::core::fdnn::model::ocr::FaaOcrRecModel;

using faa::core::fdnn::backend::kFaaTensorRT;
bool FaaArknightsDetOcrDnn::init(common::ilogger::FaaIlogger* logger, const nlohmann::json& config) {

    std::lock_guard lock(this->mutex);
    this->model.reset();
    this->model = std::make_unique<FaaOcrDetModel>();
    this->model->setLogger(logger);
    this->model->setBackend(kFaaTensorRT);
    this->model->setConfig(config);
    this->model->initBackend();
    this->model->initCtx();

    return this->isInit();
}

bool FaaArknightsDetOcrDnn::reset() {
    std::lock_guard lock(this->mutex);
    this->model.reset();
    return true;
}

bool faa::arknights::dnn::ocr::FaaArknightsRecOcrDnn::init(common::ilogger::FaaIlogger* logger,
    const nlohmann::json& config)
{
    std::lock_guard lock(this->mutex);
    this->model.reset();
    this->model = std::make_unique<FaaOcrRecModel>();
    this->model->setLogger(logger);
    this->model->setBackend(kFaaTensorRT);
    this->model->setConfig(config);
    this->model->loadVocab();
    this->model->initBackend();
    this->model->initCtx();
    return this->isInit();
}

bool faa::arknights::dnn::ocr::FaaArknightsRecOcrDnn::reset() {
    std::lock_guard lock(this->mutex);
    this->model.reset();
    return true;
}


