//
// Created by HP on 2026/12/6.
//

#ifndef FAAARKNIGHTS_FAA_ARK_MIXFORMER_V2_H
#define FAAARKNIGHTS_FAA_ARK_MIXFORMER_V2_H
#include <faa_cloud/ms/faa_cloud_ms.h>
#include <faa_core/fdnn/model/mixformer_v2/faa_mixformer_v2_model.h>
#include <faa_common/faa_export.h>
namespace faa::arknights::ms{
    class  FaaArknightsMs;
}
namespace faa::arknights::dnn::mixformerv2 {

    class FAA_CPP_EXPORT FaaArknightsMixformerV2 {

        std::mutex mutex;
        std::unique_ptr<core::fdnn::model::mixformer_v2::FaaMixformerV2Model> model;

    public:
            FaaArknightsMixformerV2(ms::FaaArknightsMs* ms);
            FaaArknightsMixformerV2();
            bool init(common::ilogger::FaaIlogger* logger, const nlohmann::json& config);
            bool reset();
            bool isInit();

            void addMixfCmd (cloud::ms::FaaCloudBaseMs* ms);
            void addMixfOper(ms::FaaArknightsMs* ms);
            void run(
                core::frame::FaaMat& org,
                core::frame::FaaMat& temp,
                const core::fdnn::model::mixformer_v2::FaaMixformerRunParam& param,
                core::fdnn::model::mixformer_v2::FaaMixformerRunResult& result
            );
    };
}
#endif //FAAARKNIGHTS_FAA_ARK_MIXFORMER_V2_H