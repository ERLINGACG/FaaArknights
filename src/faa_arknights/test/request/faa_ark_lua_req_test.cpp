//
// Created by HP on 2026/12/5.
//
#include <faa_cloud/network/faa_cloud_network.h>
#include "faa_arknights_core/script/lua/faa_ark_lua_names.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr_names.h"
#include "faa_arknights_core/cap/wgc/faa_ark_wgc_names.h"
using faa::cloud::net_work::FaaCloudNetwork;
using faa::common::ilogger::FaaIlogger;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::dnn::ocr::kFaaArkOcrOper;
using faa::arknights::cap::wgc::kFaaArkWgcStart;
using faa::arknights::script::lua::oper::kFaaArkLuaRunOper;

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

const std::string json_str= R"(
    {
        "group": "default",
        "name": "click_str",
        "agrs": {
            "str": "卫戍"
        }
    }
)";

int main() {
    try {
        open();
        send(json_str,kFaaArkLuaRunOper.data());

    } catch (const std::exception& e) {
        logger.error("open failed: {}", e.what());
        return 1;
    }
    return 0;
}