//
// Created by HP on 2026/11/24.
//

#ifndef FAAARKNIGHTS_FAA_ARK_DNN_OCR_H
#define FAAARKNIGHTS_FAA_ARK_DNN_OCR_H
#include <faa_core/fdnn/model/ocr/faa_ocr_det_model.h>
#include <faa_core/fdnn/model/ocr/faa_ocr_rec_model.h>
#include <mutex>
#include <faa_cloud/ms/faa_cloud_ms.h>
#include <faa_common/faa_export.h>
namespace  faa::arknights::ms {
    class FaaArknightsMs;
}

namespace faa::arknights::dnn::ocr {

    struct FAA_CPP_EXPORT FaaArknightsDetOcrDnn {

        std::mutex mutex;
        std::unique_ptr<core::fdnn::model::ocr::FaaOcrDetModel> model {};

        bool init(common::ilogger::FaaIlogger* logger, const nlohmann::json& config);
        bool reset();
        bool isInit() const { return model != nullptr && model->checkBackendSuccess() && model->checkCtxSuccess(); }
    };

    struct FAA_CPP_EXPORT FaaArknightsRecOcrDnn {
        std::mutex mutex;
        std::unique_ptr<core::fdnn::model::ocr::FaaOcrRecModel> model {};
        bool init(common::ilogger::FaaIlogger* logger, const nlohmann::json& config);
        bool reset();
        bool isInit() const { return model != nullptr && model->checkBackendSuccess() && model->checkCtxSuccess(); }
    };

    struct FAA_CPP_EXPORT FaaArknightsOcr {


        std::pair<std::mutex,FaaArknightsDetOcrDnn> det_dnn {};
        std::pair<std::mutex,FaaArknightsRecOcrDnn> rec_dnn {};


        FaaArknightsOcr(ms::FaaArknightsMs* cloud_ms);

        bool init(common::ilogger::FaaIlogger* logger, const nlohmann::json& config);
        bool isInit();
        bool reset();
        void addArkOcrCmd    (cloud::ms::FaaCloudBaseMs* cloud_ms);
        void addArkOcrOper(ms::FaaArknightsMs* cloud_ms);

        bool run(
            common::ilogger::FaaIlogger* logger,
            core::frame::FaaMat& mat,
            const core::fdnn::model::ocr::FaaDetRunParam& det_param,
            core::fdnn::model::ocr::FaaRecRunResults& results
        );
    };

}
#endif //FAAARKNIGHTS_FAA_ARK_DNN_OCR_H