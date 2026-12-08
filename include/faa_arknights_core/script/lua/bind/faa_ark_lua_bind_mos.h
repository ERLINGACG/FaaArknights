//
// Created by HP on 2026/12/2.
//

#ifndef FAAARKNIGHTS_FAA_ARK_LUA_BIND_MOS_H
#define FAAARKNIGHTS_FAA_ARK_LUA_BIND_MOS_H
#include <faa_common/faa_export.h>

#include "faa_arknights_core/script/lua/faa_ark_lua.h"

namespace  faa::script::lua::bind {

    void FAA_CPP_EXPORT bindMouseFunc         (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
    void FAA_CPP_EXPORT bindMouseInputFunc    (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
    void FAA_CPP_EXPORT bindMouseMoveFunc     (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
    void FAA_CPP_EXPORT bindMouseClickFunc    (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
    void FAA_CPP_EXPORT bindMouseGetPosFunc   (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
    void FAA_CPP_EXPORT bindMouseGetScaleFunc (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
}
#endif //FAAARKNIGHTS_FAA_ARK_LUA_BIND_MOS_H