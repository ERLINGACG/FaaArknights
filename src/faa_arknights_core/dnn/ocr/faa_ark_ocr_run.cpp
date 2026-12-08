//
// Created by HP on 2026/12/3.
//
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr_names.h"
using faa::arknights::dnn::ocr::FaaArknightsDetOcrDnn;
using faa::core::fdnn::model::ocr::FaaOcrDetModel;
using faa::core::fdnn::model::ocr::FaaOcrRecModel;
using faa::arknights::dnn::ocr::FaaArknightsOcr;
using faa::core::fdnn::model::ocr::FaaDetRunParam;
using faa::core::fdnn::model::ocr::FaaRecRunResults;
using faa::core::fdnn::model::ocr::FaaRecRunParam;
using faa::core::fdnn::model::ocr::FaaDetRunResults;

bool FaaArknightsOcr::run(
    common::ilogger::FaaIlogger* logger,
    core::frame::FaaMat& mat,
    const FaaDetRunParam& det_param,
    FaaRecRunResults& results
    ) {
    if (!this->isInit()) {
        if (logger) logger->error("the ocr is not init");
        return false;
    }
    if (mat.empty()){
        if (logger) logger->warn("the mat is empty");
        return false;
    }

    auto det_results = FaaDetRunResults();
    {
        std::lock_guard lock(this->det_dnn.first);
        const auto& det_model = this->det_dnn.second.model;
        det_model->run(mat, det_param, det_results);
    }
    {
        std::lock_guard lock(this->rec_dnn.first);
        const auto& rec_model = this->rec_dnn.second.model;
        auto rec_param = FaaRecRunParam();
        rec_param.det_results = det_results.result;
        rec_model->run(mat, rec_param, results);
    }

    return true;
}