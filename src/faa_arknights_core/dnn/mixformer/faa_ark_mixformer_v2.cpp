//
// Created by HP on 2026/12/6.
//
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2.h"
#include "faa_arknights_core/ms/faa_arknights_ms.h"
using faa::arknights::dnn::mixformerv2::FaaArknightsMixformerV2;

FaaArknightsMixformerV2::FaaArknightsMixformerV2(ms::FaaArknightsMs* ms) {
    this->model = std::make_unique<core::fdnn::model::mixformer_v2::FaaMixformerV2Model>();
    this->addMixfCmd(ms);
    this->addMixfOper(ms);
}

FaaArknightsMixformerV2::FaaArknightsMixformerV2()
{
    this->model = std::make_unique<core::fdnn::model::mixformer_v2::FaaMixformerV2Model>();
}

bool FaaArknightsMixformerV2::init(common::ilogger::FaaIlogger* logger, const nlohmann::json& config)
{
    {
        const auto mconfig = config.value("mixformer_v2",nlohmann::json::object());
        std::lock_guard lock(this->mutex);
        this->model.reset();
        this->model = std::make_unique<core::fdnn::model::mixformer_v2::FaaMixformerV2Model>();
        this->model->setLogger(logger);
        this->model->setBackend(core::fdnn::backend::kFaaTensorRT);
        this->model->setConfig(mconfig);
        this->model->initBackend();
        this->model->initCtx();
    }
    return this->isInit();
}

bool FaaArknightsMixformerV2::reset()
{
    std::lock_guard lock(this->mutex);
    this->model.reset();
    return true;
}

bool FaaArknightsMixformerV2::isInit()
{
    std::lock_guard lock(this->mutex);
    return this->model != nullptr && this->model->checkBackendSuccess() && this->model->checkCtxSuccess();
}
