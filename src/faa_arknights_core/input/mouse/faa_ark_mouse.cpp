//
// Created by HP on 2026/11/30.
//
#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/input/faa_ark_mouse_input.h"
using faa::arknights::input::mouse::FaaArknightsMouse;


FaaArknightsMouse::FaaArknightsMouse(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    mouse_input.setLogger(cloud_ms->getLogger());
    addMouseCmd (cloud_ms);
    addMouseOper(cloud_ms);
}

bool FaaArknightsMouse::init(const std::string& target)  {
    std::lock_guard lock(mtx);
    return mouse_input.resetTarget(target);
}
