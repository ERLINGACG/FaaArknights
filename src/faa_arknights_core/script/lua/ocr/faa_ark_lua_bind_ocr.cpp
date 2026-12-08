//
// Created by HP on 2026/12/3.
//
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_ocr.h"

#include "faa_arknights_core/ms/faa_arknights_ms.h"
#include "faa_arknights_core/ms/faa_ark_ms_utils.h"
using  faa::script::lua::FaaScriptLuaCtx;
using  faa::arknights::ms::FaaArknightsMs;
using faa::arknights::script::lua::FaaArknightsLua;
using faa::core::fdnn::model::ocr::FaaDetRunParam;
using faa::core::fdnn::model::ocr::FaaRecRunResults;
void init_ocr_closure(FaaArknightsMs* cloud_ms, FaaScriptLuaCtx& ctx,std::function<void()> cb) {

    if (!cloud_ms->getOcr().isInit()) {
        if (auto* logger = cloud_ms->getLogger();
            !cloud_ms->getOcr().init(logger,cloud_ms->getConfig())) {
            if (logger) logger->error("init ocr failed");
            ctx.ctx = {
                    {"error","init ocr failed"}
            };
            return;
        }
    }
    cb();

}

void faa::script::lua::bind::bindOcrFunc(FaaArknightsMs* cloud_ms, FaaArknightsLua* lua)
{
    using faa::arknights::ms::utils::check_and_cap_init;
    lua->lua_vm["ark"]["ocr"].bindFunc("ocr_run", [cloud_ms](FaaScriptLuaCtx& ctx) {
            init_ocr_closure(cloud_ms,ctx,[cloud_ms, &ctx](){

                auto* logger = cloud_ms->getLogger();
                auto& rbuf     = cloud_ms->getRbuf();

                auto  det_param = FaaDetRunParam();
                auto  results   = FaaRecRunResults();

                det_param.deserialize(ctx.ctx);
                auto img = core::frame::FaaMat();
                if (!check_and_cap_init(cloud_ms)){
                    ctx.ctx = {
                        {"error","check_and_cap_init failed"}
                     };
                    return;
                }
                if (!rbuf.getBuffer()->latest(img)) {
                    ctx.ctx = {
                        {"error","img_empty"}
                     };
                }
                cloud_ms->getOcr().run(logger,img,det_param,results);
                ctx.ctx = {
                    {"results",results.serialize()}
                };
                                                       // cloud_ms->getOcr().run(logger);
            });
    });
}
