//
// Created by HP on 2026/12/6.
//
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2.h"
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2_names.h"
using faa::arknights::dnn::mixformerv2::FaaArknightsMixformerV2;
using faa::arknights::dnn::mixformerv2::cmd::kFaaArknightsMixfV2Init;

void FaaArknightsMixformerV2::run(
    core::frame::FaaMat& org,
    core::frame::FaaMat& temp,
    const core::fdnn::model::mixformer_v2::FaaMixformerRunParam& param,
    core::fdnn::model::mixformer_v2::FaaMixformerRunResult& result
    )
{
    std::lock_guard lock(mutex);
    this->model->run(org,temp,param,result);
}
