//
// Created by HP on 2026/11/30.
//

#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr_names.h"
using faa::arknights::dnn::ocr::FaaArknightsDetOcrDnn;
using faa::core::fdnn::model::ocr::FaaOcrDetModel;
using faa::core::fdnn::model::ocr::FaaOcrRecModel;
using faa::arknights::dnn::ocr::FaaArknightsOcr;


void FaaArknightsOcr::addArkOcrCmd(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    cloud_ms->addCmd(kFaaArkOcrInitCmd,[this,cloud_ms](const std::string& line){
              this->init(cloud_ms->getLogger(),cloud_ms->getConfig());
        }
    );
}



