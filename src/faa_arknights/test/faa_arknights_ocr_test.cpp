//
// Created by HP on 2026/11/26.
//
#include <faa_cloud/network/faa_cloud_network.h>

#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr_names.h"
#include "faa_arknights_core/ms/names/oper/faa_ark_ms_oper.h"
#include "faa_arknights_core/cap/wgc/faa_ark_wgc_names.h"
using faa::cloud::net_work::FaaCloudNetwork;
using faa::common::ilogger::FaaIlogger;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::dnn::ocr::kFaaArkOcrOper;
using faa::arknights::cap::wgc::kFaaArkWgcStart;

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
const std::string ocr_json =
R"(
    {
        "pad": 8,
        "threshold": 0.1,
        "isSave": true,
        "save_bin":false,
        "confid": 0.1
    }
)";
int main() {
    try {
        open();
        auto start = std::chrono::high_resolution_clock::now();
        send(ocr_json,kFaaArkWgcStart);
        send(ocr_json,kFaaArkOcrOper);
        auto end = std::chrono::high_resolution_clock::now();
        logger.info("ocr cost time: {}",std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count());
    } catch (std::exception& e){
        logger.error("open cloud network failed: {}",e.what());
    }
    return 0;
}