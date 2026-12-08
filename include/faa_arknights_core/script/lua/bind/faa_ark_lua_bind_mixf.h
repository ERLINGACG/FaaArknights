//
// Created by HP on 2026/12/7.
//

#ifndef FAAARKNIGHTS_FAA_ARK_LUA_BIND_MIXF_H
#define FAAARKNIGHTS_FAA_ARK_LUA_BIND_MIXF_H
#include <faa_common/faa_export.h>
#include "faa_arknights_core/script/lua/faa_ark_lua.h"
namespace  faa::script::lua::bind {

    void FAA_CPP_EXPORT bindMixformerV2Func    (arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);
    void FAA_CPP_EXPORT bindMixformerV2TempFunc(arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua);


}
#endif //FAAARKNIGHTS_FAA_ARK_LUA_BIND_MIXF_H