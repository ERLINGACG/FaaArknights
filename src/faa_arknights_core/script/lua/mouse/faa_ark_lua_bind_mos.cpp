//
// Created by HP on 2026/12/2.
//
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_mos.h"

#include <faa_core/input/mouse/faa_mouse_params_build.h>
#include <faa_core/input/public/faa_return_message.h>

#include "faa_arknights_core/ms/faa_arknights_ms.h"
using faa::core::input::FaaReturnMessage;
using faa::core::input::mouse::json_to_faa_mouse_params;
using faa::script::lua::FaaScriptLuaCtx;
using faa::arknights::ms::FaaArknightsMs;
using faa::arknights::script::lua::FaaArknightsLua;
using faa::core::input::FaaReturnMessage;
void init_mouse_closure(FaaArknightsMs* cloud_ms, FaaScriptLuaCtx& ctx, const std::function<void()>& call) {
    auto& mouse = cloud_ms->getMouseInput();
    if (!mouse.isInit()){
        if (!mouse.init("明日方舟")){
            ctx.ctx["error"] = "mouse init failed";
            return;
        }
    }
    call();
}

void faa::script::lua::bind::bindMouseFunc(FaaArknightsMs* cloud_ms, FaaArknightsLua* lua)
{
    bindMouseInputFunc   (cloud_ms, lua);
    bindMouseGetPosFunc  (cloud_ms, lua);
    bindMouseGetScaleFunc(cloud_ms, lua);
    bindMouseMoveFunc    (cloud_ms, lua);
    bindMouseClickFunc   (cloud_ms, lua);
}


void faa::script::lua::bind::bindMouseInputFunc(FaaArknightsMs* cloud_ms, FaaArknightsLua* lua)
{
      lua->lua_vm["ark"]["mouse"].bindFunc("input",[cloud_ms](FaaScriptLuaCtx& ctx){
                init_mouse_closure(cloud_ms, ctx, [&ctx, cloud_ms](){
                    auto* logger = cloud_ms->getLogger();
                    auto& mouse = cloud_ms->getMouseInput();
                    const auto params = json_to_faa_mouse_params(
                        ctx.ctx,
                        mouse.mouse_input.getScale()
                    );
                    auto rmsg = FaaReturnMessage();
                    for (auto& param : params) {
                        {
                            std::lock_guard lock(mouse.mtx);
                            mouse.mouse_input.apply(param, rmsg);
                        }
                        if (!rmsg.error.empty()) {
                            ctx.ctx["error"] = rmsg.error;
                            return;
                        }
                    }
                    ctx.ctx["result"] = "success";
                });
      }) ;
}

void faa::script::lua::bind::bindMouseMoveFunc(FaaArknightsMs* cloud_ms,
    FaaArknightsLua* lua)
{
    lua->lua_vm["ark"]["mouse"].bindFunc("move",[cloud_ms](FaaScriptLuaCtx& ctx){
       init_mouse_closure(cloud_ms, ctx, [&ctx, cloud_ms](){
            using core::input::mouse::json_to_mouse_move_params;

            const auto& mouse = cloud_ms->getMouseInput();
            auto params = json_to_mouse_move_params(ctx.ctx, mouse.mouse_input.getScale());

            auto rmsg = FaaReturnMessage();
            mouse.mouse_input.moveMouse(params, rmsg);
            if (!rmsg.error.empty()) {
                ctx.ctx = {
                    {"error", rmsg.error}
                };
                return;
            }
            ctx.ctx = {
                {"result", "success"}
            };
       });
   }) ;
}

void faa::script::lua::bind::bindMouseClickFunc(FaaArknightsMs* cloud_ms,
    FaaArknightsLua* lua)
{
    lua->lua_vm["ark"]["mouse"].bindFunc("click",[cloud_ms](FaaScriptLuaCtx& ctx){
       init_mouse_closure(cloud_ms, ctx, [&ctx, cloud_ms](){

            using faa::core::input::mouse::json_to_mouse_click_params;

            auto params = json_to_mouse_click_params(ctx.ctx);
            auto rmsg = FaaReturnMessage();
            const auto& mouse = cloud_ms->getMouseInput();

            mouse.mouse_input.clickMouse(params, rmsg);
            if (!rmsg.error.empty()) {
                ctx.ctx = {
                    {"error", rmsg.error}
                };
                return;
            }
            ctx.ctx = {
                {"result", "success"}
            };
       });
   }) ;
}

void faa::script::lua::bind::bindMouseGetPosFunc(FaaArknightsMs* cloud_ms,
                                                 FaaArknightsLua* lua)
{
    lua->lua_vm["ark"]["mouse"].bindFunc("get_pos",[cloud_ms](FaaScriptLuaCtx& ctx){
        init_mouse_closure(cloud_ms, ctx, [&ctx, cloud_ms](){
             const auto& mouse = cloud_ms->getMouseInput();
             auto  [x,y] = mouse.mouse_input.getMousePos();
             ctx.ctx["result"]["x"] = x;
             ctx.ctx["result"]["y"] = y;
        });
    }) ;
}

void faa::script::lua::bind::bindMouseGetScaleFunc(FaaArknightsMs* cloud_ms,
    FaaArknightsLua* lua)
{
    lua->lua_vm["ark"]["mouse"].bindFunc("get_scale",[cloud_ms](FaaScriptLuaCtx& ctx){
        const auto& mouse            = cloud_ms->getMouseInput();
        ctx.ctx["result"]["scale"] = mouse.mouse_input.getScale();
    }) ;
}
