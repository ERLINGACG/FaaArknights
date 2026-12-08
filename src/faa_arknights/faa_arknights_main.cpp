//
// Created by HP on 2026/11/20.
//
#include <fstream>
#include <iostream>
#include <faa_common/ilogger/faa_ilogger.h>
#include "faa_arknights_core/ms/faa_arknights_ms.h"
#include <nlohmann/json.hpp>
using faa::arknights::ms::FaaArknightsMs;
using faa::common::ilogger::FaaIlogger;
using json = nlohmann::json;

auto logger = FaaIlogger();
auto ms = FaaArknightsMs();


auto config() {

    std::ifstream json_file       ("./config/net_work_config.json");
    std::ifstream ocr_Det_config  ("./config/ocr/trt/ocr_det_config.json");
    std::ifstream ocr_Rec_config  ("./config/ocr/trt/ocr_rec_config.json");
    std::ifstream lua_config      ("./config/script/lua_config.json");
    std::ifstream temp_config     ("./config/temp/tem_config.json");
    std::ifstream mixformer_config("./config/mixf/mixfomer_v2_config.json");

    json j = json::parse(json_file);
    json ocr_det_j = json::parse(ocr_Det_config);
    json ocr_rec_j = json::parse(ocr_Rec_config);
    json lua_j     = json::parse(lua_config);
    json temp_j    = json::parse(temp_config);
    json mixformer_j = json::parse(mixformer_config);

    j["ocr"]["det"]   = std::move(ocr_det_j);
    j["ocr"]["rec"]   = std::move(ocr_rec_j);
    j["mixformer_v2"] = std::move(mixformer_j);
    j["lua"]          = std::move(lua_j);
    j["input"]["scale"] = 1.25;
    j["temp"]              = std::move(temp_j.value("temp",nlohmann::json::object()));
    ms.setLogger(&logger);
    ms.setConfig(j);
}


auto init() {

    ms.setThreadPool(20);
    ms.setNetwork();
    ms.setInfo();
    ms.start();
    ms.loop();

}
int main() {
    try {
        config();
        init();
    } catch (const std::exception& e) {
        logger.error("faa_arknights_main error: {}", e.what());
    }
    return  0;
}