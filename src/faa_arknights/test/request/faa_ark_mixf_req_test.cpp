//
// Created by HP on 2026/12/5.
//
#include <faa_cloud/network/faa_cloud_network.h>
#include "faa_arknights_core/script/lua/faa_ark_lua_names.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr_names.h"
#include "faa_arknights_core/cap/wgc/faa_ark_wgc_names.h"
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2.h"
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2_names.h"
using faa::cloud::net_work::FaaCloudNetwork;
using faa::common::ilogger::FaaIlogger;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::dnn::ocr::kFaaArkOcrOper;
using faa::arknights::cap::wgc::kFaaArkWgcStart;

using faa::arknights::script::lua::oper::kFaaArkLuaRunOper;
using faa::arknights::dnn::mixformerv2::oper::kFaaArknightsMixfV2Run;

auto logger = FaaIlogger();
auto cloud_network = FaaCloudNetwork();
const std::string   host  = "127.0.0.1";
const std::uint16_t port  = 10090;
auto open() {
    auto config  = nlohmann::json::object();
    config["port"] = 8081;
    cloud_network.setLogger(&logger);
    cloud_network.init(config);
}
auto send(const std::string& str,const std::string& method) {

    auto protocol = FaaCloudProtocol();
    protocol.setMethod(method);
    protocol.setBody(nlohmann::json::parse(str));
    auto start = std::chrono::high_resolution_clock::now();
    if (!cloud_network.sendMessage(host,port,protocol)) {
        logger.error("send message failed");
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::vector<char> buffer (65507);
    start = std::chrono::high_resolution_clock::now();
    cloud_network.getMessage(buffer,protocol);
    end = std::chrono::high_resolution_clock::now();
    logger.info("use {} ms receive message : {}",
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count(),
        protocol.body.body.dump(2)
        );
}
// void FaaMixformerRunParam::deserialize(const nlohmann::json& json) {
//     enable_debug_draw = json.value("enable_debug_draw", false);
//     debug_save_path   = json.value("debug_save_path", "det_mixf.png");
//     search_x          = json.value("search_x", 0);
//     search_y          = json.value("search_y", 0);
//     search_w          = json.value("search_w", 0);
//     search_h          = json.value("search_h", 0);
//     step              = json.value("step", 112);
//     score_threshold   = json.value("score_threshold", 0.5);
//     nms_threshold     = json.value("nms_threshold", 0.5);
//     max_targets       = json.value("max_targets", 1);
// }
const std::string json_str= R"(
    {

        "tp_group": "str_protocol",
        "tp_name":  "hold_on_ioc",
        "enable_debug_draw": true,
        "score_threshold": 0.5,
        "max_targets": 1,
        "nms_threshold": 0.5,
        "debug_save_path": "det_mixf3.png"
    }
)";

int main() {
    try {
        open();
        send(json_str,kFaaArknightsMixfV2Run.data());

    } catch (const std::exception& e) {
        logger.error("open failed: {}", e.what());
        return 1;
    }
    return 0;
}