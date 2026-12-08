//
// Created by HP on 2026/12/4.
//
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr_names.h"
#include "faa_arknights_core/ms/faa_arknights_ms.h"
#include "faa_arknights_core/ms/faa_ark_ms_utils.h"
using faa::core::fdnn::model::ocr::FaaOcrDetModel;
using faa::core::fdnn::model::ocr::FaaOcrRecModel;
using faa::core::fdnn::model::ocr::FaaDetRunParam;
using faa::core::fdnn::model::ocr::FaaRecRunResults;
using faa::core::fdnn::model::ocr::FaaRecRunParam;
using faa::core::fdnn::model::ocr::FaaDetRunResults;
using faa::core::frame::FaaMat;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::dnn::ocr::kFaaArkOcrOper;
using faa::arknights::dnn::ocr::FaaArknightsOcr;
using faa::arknights::dnn::ocr::FaaArknightsDetOcrDnn;
using faa::arknights::cap::wgc::WgcCapState;
using faa::arknights::ms::FaaArknightsMs;
using faa::arknights::ms::utils::sync_send;
void FaaArknightsOcr::addArkOcrOper(FaaArknightsMs* cloud_ms)
{
    cloud_ms->addOperator(kFaaArkOcrOper, [cloud_ms,this](FaaCloudProtocol& protocol) {

        sync_send(cloud_ms,protocol,[cloud_ms,this,&protocol]() {
            auto* logger      = cloud_ms->getLogger();
            auto& rbuf= cloud_ms->getRbuf();
            auto& cap   = cloud_ms->getWgc();

            if (!this->isInit()){
                if (!this->init(logger,cloud_ms->getConfig())) {
                    protocol.setBody({ {"error","ocr init failed"} });
                    return;
                }
            }
            auto det_param   = FaaDetRunParam(); det_param.deserialize(protocol.getBody().body);
            auto rec_results = FaaRecRunResults();
            auto mat = FaaMat();
            if (!rbuf.buffer->latest(mat)) {
                if (!cap.isRunning()) {
                    if (!cap.init(logger,"明日方舟")) {
                        protocol.setBody({ {"error","ocr oper: cap init failed"} });
                    }
                }
            }
            else if (mat.empty()) {
                protocol.setBody({ {"error","ocr oper: mat is empty"} });;
            }
            else {
                this->run(logger,mat,det_param,rec_results);
                protocol.setBody(rec_results.serialize());
            }
        });

    });
}