//
// Created by HP on 2026/12/5.
//
#include "faa_arknights_core/resource/temp/faa_ark_temp_res.h"
using faa::arknights::resource::temp::FaaArknightsTempResource;


FaaArknightsTempResource::FaaArknightsTempResource(cloud::ms::FaaCloudBaseMs* arknights_ms)
{
    this->temp_resources = std::make_shared<core::resources::FaaMatSqliteResources>();
    this->addTempCmd(arknights_ms);
}

void FaaArknightsTempResource::setConfig(const nlohmann::json& config, common::ilogger::FaaIlogger* logger) const
{
    auto temp_config = config.value("temp",nlohmann::json::object());
    auto temp_db_path      = temp_config.value("temp_db_path","");
    this->temp_resources->open(temp_db_path,logger);
}
