//
// Created by HP on 2026/11/30.
//

#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/input/faa_ark_keyboard_input.h"
#include "faa_arknights_core/input/faa_ark_keyboard_names.h"

using faa::arknights::input::keyboard::FaaArknightsKeyboard;
using faa::cloud::net_work::FaaCloudProtocol;
#include <faa_core/input/keyboard/faa_keyboard_params_build.h>
using faa::core::input::keyboard::faa_keyboard_params_to_json;
using faa::core::input::keyboard::json_to_faa_keyboard_params;

void FaaArknightsKeyboard::active() {
    if (!isInit()) {
        if (!this->init("明日方舟")) {
            return;
        }
    }
    std::lock_guard lock(this->mtx);
    keyboard_input.active();
}

void FaaArknightsKeyboard::apply(FaaCloudProtocol& protocol)
{
    auto params = json_to_faa_keyboard_params(protocol.getBody().body);
    auto rmsg   = core::input::FaaReturnMessage();
    if (!isInit()) {
        if (!this->init("明日方舟")) {
            std::string emsg = "keyboard not init";
            protocol.setBody({
                {
                   "error",
                   emsg
                }
            });
            return;
        }
    }
    {
            std::lock_guard lock(this->mtx);
            this->keyboard_input.apply(params, rmsg);
    }

    std::string msg = "keyboard apply success";
    if (!rmsg.error.empty()) {
            msg = rmsg.error;
    }
    protocol.setBody({
            {
               "result",
                msg
            }
    });

}


void FaaArknightsKeyboard::addKeyBoardOper(cloud::ms::FaaCloudBaseMs* cloud_ms) {

    cloud_ms->addOperator(kFaaArkKbMethod,
    [this,cloud_ms](FaaCloudProtocol& protocol) {
        auto* logger = cloud_ms->getLogger();
        if (logger) logger->info("add keyboard method");
        try {
            this->apply(protocol);
        } catch (std::exception& e) {
           if (logger) logger->error(e.what());
        }
        if (
            auto [host, port] = protocol.getRbHost();
            !cloud_ms->getNetwork()->sendMessage(host, port, protocol)
        ){
            if (logger) logger->error("send keyboard method failed");
        }
    });

    cloud_ms->addOperator(kFaaArkActiveMethod, [this, cloud_ms](FaaCloudProtocol& protocol) {
        auto* logger = cloud_ms->getLogger();
        if (logger) logger->info("add keyboard active method");
       try {
           this->active();
       } catch (std::exception& e) {
          if (logger) logger->error(e.what());
       }
        protocol.setBody({
            {
               "result",
                ""
            }
        });
        if (
            auto [host, port] = protocol.getRbHost();
            !cloud_ms->getNetwork()->sendMessage(host, port, protocol)
        ){
            if (logger) logger->error("send keyboard method failed");
        }
    });
}