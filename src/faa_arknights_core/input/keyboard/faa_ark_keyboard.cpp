//
// Created by HP on 2026/11/30.
//
#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/input/faa_ark_keyboard_input.h"
using faa::arknights::input::keyboard::FaaArknightsKeyboard;

FaaArknightsKeyboard::FaaArknightsKeyboard(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    keyboard_input.setLogger(cloud_ms->getLogger());
    addKeyBoardCmd(cloud_ms);
    addKeyBoardOper(cloud_ms);
}

bool FaaArknightsKeyboard::init(const std::string& target)  {
    std::lock_guard lock(this->mtx);
    return keyboard_input.resetTarget(target);
}
