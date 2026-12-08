//
// Created by HP on 2026/12/7.
//
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_mixf.h"
#include "faa_arknights_core/ms/faa_arknights_ms.h"
#include <faa_script/lua/faa_script_lua_ctx.h>

#include "faa_arknights_core/ms/faa_ark_ms_utils.h"
using faa::script::lua::FaaScriptLuaCtx;
using faa::core::frame::FaaMat;
using faa::arknights::ms::FaaArknightsMs;
using faa::arknights::ms::utils::check_and_cap_init;
using faa::core::fdnn::model::mixformer_v2::FaaMixformerRunParam;
using faa::core::fdnn::model::mixformer_v2::FaaMixformerRunResult;

void init_mixf_closure(FaaArknightsMs* cloud_ms, FaaScriptLuaCtx& ctx, const std::function<void()>& call) {
    auto& mixformer = cloud_ms->getMixformerV2();

    if (!mixformer.isInit()){
        if (!mixformer.init(cloud_ms->getLogger(),cloud_ms->getConfig())){
            ctx.ctx= {
                {"error","mixformer init failed"},
            };
            return;
        }
    }
    if (!check_and_cap_init(cloud_ms)){
        ctx.ctx= {
            {"error","cap init failed and not start"},
        };
        return;
    }
    call();
}

void faa::script::lua::bind::bindMixformerV2Func(FaaArknightsMs* cloud_ms, arknights::script::lua::FaaArknightsLua* lua) {

    lua->lua_vm["ark"]["mixformerv2"].bindFunc("run",[cloud_ms](FaaScriptLuaCtx& ctx){

        init_mixf_closure(cloud_ms, ctx, [&ctx, cloud_ms](){

            auto& mixformer = cloud_ms->getMixformerV2();
            const auto tp_group= ctx.ctx.value("tp_group","");
            const auto tp_name = ctx.ctx.value("tp_name","");

            auto& rbuf     = cloud_ms->getRbuf();
            auto& tres= cloud_ms->getTempRes().getTempResources();

            auto or_mat = FaaMat();
            auto tp_mat = FaaMat();

            if (!tres->query(tp_group,tp_name,tp_mat) || tp_mat.empty()){
                ctx.ctx = {
                    {"error","query temp mat failed"},
                };
                return;
            }
            if (!rbuf.buffer->latest(or_mat) || or_mat.empty()){
                ctx.ctx = {
                    {"error","get rbuf mat failed"},
                };
                return;
            }
            auto param  = FaaMixformerRunParam();
            auto result = FaaMixformerRunResult();

            param.deserialize(ctx.ctx);
            mixformer.run(or_mat,tp_mat,param,result);
            ctx.ctx = {
                {"result",result.serialize()},
            };

        });
    });

}

void faa::script::lua::bind::bindMixformerV2TempFunc(
    FaaArknightsMs* cloud_ms,
    arknights::script::lua::FaaArknightsLua* lua)
{
    // lua->lua_vm["ark"]["mixformerv2"].bindFunc("get_groups",[cloud_ms](FaaScriptLuaCtx& ctx)
    // {
    //     auto groups = cloud_ms->getTempRes().getTempResources()->listGroupNames();
    //     ctx.ctx = {
    //         {"groups",groups},
    //     };
    // });
    // lua->lua_vm["ark"]["mixformerv2"].bindFunc("get_names",[cloud_ms](FaaScriptLuaCtx& ctx)
    // {
    //     const auto group = ctx.ctx.value("group","");
    //     if (group.empty()){
    //         ctx.ctx = {
    //             {"error","group is empty"},
    //         };
    //         return;
    //     }
    //     auto names = cloud_ms->getTempRes().getTempResources()->listNames(group);
    //     ctx.ctx = {
    //         {"names",names},
    //     };
    // });
}