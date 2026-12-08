//
// Created by HP on 2026/12/6.
//
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2.h"
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2_names.h"
using faa::arknights::dnn::mixformerv2::FaaArknightsMixformerV2;
using faa::arknights::dnn::mixformerv2::cmd::kFaaArknightsMixfV2Init;

void FaaArknightsMixformerV2::addMixfCmd(cloud::ms::FaaCloudBaseMs* ms) {
    ms->addCmd(kFaaArknightsMixfV2Init.data(),[this,ms](const std::string& cmd_name)
    {
        this->init(ms->getLogger(),ms->getConfig());
    });
}


