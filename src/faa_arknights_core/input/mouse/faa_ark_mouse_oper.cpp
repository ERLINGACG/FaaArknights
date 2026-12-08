//
// Created by HP on 2026/11/30.
//

#include <faa_core/input/mouse/faa_mouse_params_build.h>

#include "faa_arknights_core/input/faa_ark_mouse_input.h"
#include "faa_arknights_core/input/faa_ark_mouse_names.h"
using faa::arknights::input::mouse::FaaArknightsMouse;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::core::input::mouse::json_to_faa_mouse_params;
using faa::core::input::FaaReturnMessage;

void FaaArknightsMouse::setConfig(const nlohmann::json& config)
{
    const auto input = config.value("input",nlohmann::json::object());
    this->mouse_input.setScale(input.value("scale",1.f));
}

void FaaArknightsMouse::apply(FaaCloudProtocol& protocol) {

    if (!isInit()) {
        if (!this->init("明日方舟")) {
                protocol.setBody({
                    {"error","init mouse target failed"}
                    }
                );
                return;
        }
    }
    auto params = json_to_faa_mouse_params(protocol.getBody().body);
    auto msg = FaaReturnMessage();

    for (const auto& it : params) {
        {
            std::lock_guard lock (this->mtx);
            this->mouse_input.apply(it,msg);
        }
        if (!msg.error.empty()) {
            break;
        }
     };
    if (!msg.error.empty()) {
        protocol.setBody({
                {"error",msg.error}
                }
            );
    }else {
        protocol.setBody(
            {
                {"result","success"}
            }
       );
    }

}

void FaaArknightsMouse::addMouseOper(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    cloud_ms->addOperator(kFaaArkMouseMethod,[this,cloud_ms](FaaCloudProtocol& protocol){
        auto* logger = cloud_ms->getLogger();
        try {
            apply(protocol);
        } catch (const std::exception& e) {
            logger->error("mouse_input error: {}", e.what());
        }
        if (auto [host , port] = protocol.getRbHost();
            !cloud_ms->getNetwork()->sendMessage(host,port,protocol)
        ) {
            logger->error("mouse_input send error: {}", host);
        }
    }
  );

}
