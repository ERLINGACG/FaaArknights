//
// Created by HP on 2026/12/8.
//
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_rbuf.h"
#include <faa_script/lua/faa_script_lua.h>

#include "faa_arknights_core/ms/faa_arknights_ms.h"
using  faa::script::lua::FaaScriptLuaCtx;

void faa::script::lua::bind::bindRBufFunc(arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua) {
    lua->lua_vm["ark"]["rbuf"].bindFunc("get_resolution",[cloud_ms](FaaScriptLuaCtx& ctx){
                        auto& rbuf= cloud_ms->getRbuf();
                        auto [col ,row] = rbuf.getImgResolution();
                        ctx.ctx = {
                            {"h",static_cast<int>(row)},
                            {"w",static_cast<int>(col)}
                        };
        }
    );
}
