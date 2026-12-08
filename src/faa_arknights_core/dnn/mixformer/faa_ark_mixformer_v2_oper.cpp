//
// Created by HP on 2026/12/6.
//
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2.h"
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2_names.h"
#include "faa_arknights_core/ms/faa_ark_ms_utils.h"

using faa::arknights::dnn::mixformerv2::FaaArknightsMixformerV2;
using faa::arknights::dnn::mixformerv2::oper::kFaaArknightsMixfV2Run;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::core::fdnn::model::mixformer_v2::FaaMixformerRunParam;
using faa::core::fdnn::model::mixformer_v2::FaaMixformerRunResult;
using faa::core::frame::FaaMat;
using faa::arknights::ms::utils::check_and_cap_init;
using faa::arknights::ms::utils::sync_send;
void FaaArknightsMixformerV2::addMixfOper(ms::FaaArknightsMs* ms)
{
    ms->addOperator(kFaaArknightsMixfV2Run.data(),[this,ms](FaaCloudProtocol& protocol){
      sync_send(ms,protocol,[this,ms, &protocol](){
            if(!check_and_cap_init(ms)){
                protocol.setBody({{"error","cap not init"}});
                return;
            }
            if (!this->isInit()){
                this->init(ms->getLogger(),ms->getConfig());
            }
            auto tp_group= protocol.getBody().body.value("tp_group","");
            auto tp_name = protocol.getBody().body.value("tp_name","");
            auto param = FaaMixformerRunParam();
            auto result = FaaMixformerRunResult();

            auto* logger = ms->getLogger();
            const auto& rbuf  = ms->getRbuf();
            const auto& tp_res= ms->getTempRes().getTempResources();

            param.deserialize(protocol.getBody().body);
            auto or_mat = FaaMat();
            auto tp_mat = FaaMat();
            if (!rbuf.buffer->latest(or_mat)) {
                protocol.setBody({{"error","rbuf empty"}});
                return;
            }
            if (!tp_res->query(tp_group,tp_name,tp_mat,logger)){
                protocol.setBody({{"error","tp res query failed"}});
                return;
            };
            if (or_mat.empty() || tp_mat.empty()){
                protocol.setBody({{"error","mat empty"}});
                return;
            }

            this->run(or_mat,tp_mat,param,result);
            protocol.setBody(result.serialize());
        }
      );
    });
}
