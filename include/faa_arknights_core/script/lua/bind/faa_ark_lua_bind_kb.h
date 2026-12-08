//
// Created by HP on 2026/12/2.
//

#ifndef FAAARKNIGHTS_FAA_ARK_LUA_BIND_KB_H
#define FAAARKNIGHTS_FAA_ARK_LUA_BIND_KB_H
#include "faa_arknights_core/script/lua/faa_ark_lua.h"
#include <faa_common/faa_export.h>
namespace  faa::script::lua::bind {

    void FAA_CPP_EXPORT bindKeyBoardFunc      (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
    void FAA_CPP_EXPORT bindKeyBoardInputFunc (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
    void FAA_CPP_EXPORT bindKeyBoardActiveFunc(arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);

}
#endif //FAAARKNIGHTS_FAA_ARK_LUA_BIND_KB_H