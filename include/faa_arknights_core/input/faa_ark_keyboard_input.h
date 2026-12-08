//
// Created by HP on 2026/11/23.
//

#ifndef FAAARKNIGHTS_FAA_ARK_KEYBOARD_INPUT_H
#define FAAARKNIGHTS_FAA_ARK_KEYBOARD_INPUT_H
#include <faa_core/input/keyboard/faa_keyboard_input.h>
#include <faa_common/faa_export.h>
#include <mutex>
namespace faa::arknights::input::keyboard {

    struct FAA_CPP_EXPORT FaaArknightsKeyboard {

        core::input::keyboard::FaaKeyboardInput keyboard_input {};
        std::mutex mtx;
        std::atomic<bool> isInitialized {false};

        explicit FaaArknightsKeyboard(cloud::ms::FaaCloudBaseMs* cloud_ms);
        bool init(const std::string& target) ;
        bool isInit() const { return keyboard_input.isInit();}
        void active();
        void apply(cloud::net_work::FaaCloudProtocol& protocol);

        void addKeyBoardCmd(cloud::ms::FaaCloudBaseMs* cloud_ms);
        void addKeyBoardOper(cloud::ms::FaaCloudBaseMs* cloud_ms);
    };
}
#endif //FAAARKNIGHTS_FAA_ARK_KEYBOARD_INPUT_H