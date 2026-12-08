
//
// Created by HP on 2026/12/8.
//
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_temp_res.h"
#include "faa_arknights_core/ms/faa_arknights_ms.h"
void faa::script::lua::bind::bindTempResFunc(arknights::ms::FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua)
{

    lua->lua_vm["ark"]["temp_res"].bindFunc("get_groups",[cloud_ms](FaaScriptLuaCtx& ctx)
    {
        auto groups = cloud_ms->getTempRes().getTempResources()->listGroupNames();
        ctx.ctx = {
            {"groups",groups},
        };
    });

    lua->lua_vm["ark"]["temp_res"].bindFunc("get_names",[cloud_ms](FaaScriptLuaCtx& ctx)
    {
        const auto group = ctx.ctx.value("group","");
        if (group.empty()){
            ctx.ctx = {
                {"error","group is empty"},
            };
            return;
        }
        auto names = cloud_ms->getTempRes().getTempResources()->listNames(group);
        ctx.ctx = {
            {"names",names},
        };
    });
}
