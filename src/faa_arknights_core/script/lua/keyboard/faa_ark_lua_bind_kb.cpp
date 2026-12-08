//
// Created by HP on 2026/12/2.
//
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_kb.h"

#include <faa_core/input/keyboard/faa_keyboard_params_build.h>

#include "faa_arknights_core/ms/faa_arknights_ms.h"
using faa::core::input::keyboard::json_to_faa_keyboard_params;
using faa::core::input::FaaReturnMessage;
using faa::script::lua::FaaScriptLuaCtx;
using faa::arknights::ms::FaaArknightsMs;
using faa::arknights::script::lua::FaaArknightsLua;

void init_closure(FaaArknightsMs* cloud_ms, FaaScriptLuaCtx& ctx, const std::function<void()>& init) {
    auto* logger = cloud_ms->getLogger();
    auto& keyboard = cloud_ms->getKeyBoardInput();
    if (!keyboard.isInit()) {
        if (!keyboard.init("明日方舟")) {
            logger->warn("keyboard init failed");
            ctx.ctx["error"] = "keyboard init failed";
            return;
        }
    }
    init();
}

void faa::script::lua::bind::bindKeyBoardFunc(FaaArknightsMs* cloud_ms,
    FaaArknightsLua* lua) {

    bindKeyBoardInputFunc(cloud_ms, lua);
    bindKeyBoardActiveFunc(cloud_ms, lua);
}

void faa::script::lua::bind::bindKeyBoardInputFunc(FaaArknightsMs* cloud_ms, FaaArknightsLua* lua) {

        lua->lua_vm["ark"]["keyboard"].bindFunc("input",[cloud_ms](FaaScriptLuaCtx& ctx) {

                init_closure(cloud_ms, ctx, [cloud_ms, &ctx]() {
                    auto& keyboard = cloud_ms->getKeyBoardInput();
                    const auto param = json_to_faa_keyboard_params(ctx.ctx);
                    auto rmsg                  = FaaReturnMessage();
                    {
                        std::lock_guard lock(keyboard.mtx);
                        keyboard.keyboard_input.apply(param, rmsg);
                    }
                    if (!rmsg.error.empty()){
                        ctx.ctx["error"] = rmsg.error;
                    }else {
                        ctx.ctx["result"] = "keyboard apply success";
                    }
                });
        });
}

void faa::script::lua::bind::bindKeyBoardActiveFunc(FaaArknightsMs* cloud_ms,
    FaaArknightsLua* lua)
{
    lua->lua_vm["ark"]["keyboard"].bindFunc("active",[cloud_ms](FaaScriptLuaCtx& ctx) {

                init_closure(cloud_ms, ctx, [cloud_ms, &ctx]() {
                    auto& keyboard = cloud_ms->getKeyBoardInput();
                    auto param = json_to_faa_keyboard_params(ctx.ctx);
                    {
                        std::lock_guard lock(keyboard.mtx);
                        keyboard.keyboard_input.active();
                    }
                    ctx.ctx["result"] = "keyboard active success";
                });
        });
}
