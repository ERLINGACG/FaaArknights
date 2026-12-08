//
// Created by HP on 2026/11/23.
//

#ifndef FAAARKNIGHTS_FAA_ARK_MOUSE_INPUT_H
#define FAAARKNIGHTS_FAA_ARK_MOUSE_INPUT_H
#include <mutex>
#include <faa_core/input/mouse/faa_mouse_input.h>
#include <faa_common/faa_export.h>
#include <faa_cloud/ms/faa_cloud_ms.h>
namespace faa::arknights::input::mouse {

    struct FAA_CPP_EXPORT FaaArknightsMouse {

        std::mutex mtx;
        core::input::mouse::FaaMouseInput mouse_input{};

        explicit FaaArknightsMouse(cloud::ms::FaaCloudBaseMs* cloud_ms);
        bool init(const std::string& target);
        bool isInit() const {
            return mouse_input.isInit();
        }
        void setConfig(const nlohmann::json& config);

        void apply(cloud::net_work::FaaCloudProtocol& protocol);
        void addMouseCmd (cloud::ms::FaaCloudBaseMs* cloud_ms);
        void addMouseOper(cloud::ms::FaaCloudBaseMs* cloud_ms);
    };
}
#endif //FAAARKNIGHTS_FAA_ARK_MOUSE_INPUT_H