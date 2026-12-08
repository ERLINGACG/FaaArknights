//
// Created by HP on 2026/11/23.
//
#include <faa_cloud/network/faa_cloud_network.h>
#include "faa_arknights_core/ms/names/oper/faa_ark_ms_oper.h"
using faa::cloud::net_work::FaaCloudNetwork;
using faa::common::ilogger::FaaIlogger;
using faa::cloud::net_work::FaaCloudProtocol;

auto logger = FaaIlogger();
auto cloud_network = FaaCloudNetwork();
const std::string   host  = "127.0.0.1";
const std::uint16_t port  = 10090;
/** *
   *  {
   *      "push_method": "SERIAL",
   *      "input_type": "SEND",
   *      "keys": [
   *          {
   *          "key": "A",
   *          "count": 1,
   *          "hold_time": 500
   *          }
   *      ]
   *   }
   */
const std::string input_key_json =
R"(
  {
      "push_method": "SERIAL",
      "input_type": "SEND",
      "keys": [
          {
          "key": "ESC",
          "count": 1,
          "hold_time": 500
          }
      ]
   }
)";


const std::string mouse_input_json =
R"(
    {
      "mouse_list":[
            {
              "type":"move",
              "coordinateSystem":"client",
              "x":560,
              "y":500,
              "scale":1.25,
              "steps":0,
              "durationMs":0
            },
            {
              "type":"click",
              "clickMode":"serial",
              "buttons":[
                    {
                        "button":"",
                        "yieldTime":0,
                        "holdTime":0,
                        "count":1
                   }
              ]
            }
        ]
    }
)";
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

    if (!cloud_network.sendMessage(host,port,protocol)) {
        logger.error("send message failed");
    }
    std::vector<char> buffer (65507);
    cloud_network.getMessage(buffer,protocol);
    logger.info("receive message: {}",protocol.serialize().dump());
}

int main() {
    try{
        open();
        send(input_key_json,kFaaArkActiveMethod);
        // send(input_key_json,kFaaArkKbMethod);
        send(mouse_input_json,kFaaArkMouseMethod);

    }catch(std::exception& e){
        logger.error(e.what());
    }
    return 0;

}
