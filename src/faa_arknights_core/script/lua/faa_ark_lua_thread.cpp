//
// Created by HP on 2026/11/30.
//
#include "faa_arknights_core/script/lua/faa_ark_lua.h"
#include "faa_arknights_core/script/lua/faa_ark_lua_names.h"
using faa::arknights::script::lua::FaaArknightsLua;
using faa::script::lua::FaaLuaState::FREE;
using faa::cloud::net_work::FaaCloudProtocol;




void FaaArknightsLua::addLuaWorkerThread(cloud::ms::FaaCloudBaseMs* cloud_ms)  {

    cloud_ms->addThread(kFaaArkLuaThreadName,std::thread([this,cloud_ms](){

                auto* logger = cloud_ms->getLogger();
                while (true) {
                    if (!cloud_ms->isRunning()){
                        break;
                    }
                    FaaCloudProtocol protocol;
                    if (!this->pop(protocol)){
                        std::this_thread::sleep_for(std::chrono::milliseconds(1));
                        continue;
                    }
                    auto path      = protocol.getBody().body.value(data::kFaaArkLuaPath,"");
                    auto args = protocol.getBody().body.value(data::kFaaArkLuaArgs,nlohmann::json::object());
                    if (path.empty()) {
                        if (logger) logger->error("lua path is empty");
                        continue;
                    }
                    std::filesystem::path lua_path(path);
                    if (!std::filesystem::exists(lua_path)) {
                        if (logger) logger->error("lua path {} not exists",lua_path.string());
                        continue;
                    }
                    std::string emsg;
                    auto ctx = faa::script::lua::FaaScriptLuaCtx();
                    try {
                        ctx = this->lua_vm.execute(lua_path,args);
                    }catch(std::exception& e) {
                        if (logger) logger->error("lua execute error: {}",e.what());
                        emsg = e.what();
                    }

                    if (auto [host, port] = protocol.getRbHost();
                        !host.empty() && port != 0
                    ) {
                        if (!emsg.empty()) {
                           protocol.setBody({
                               {"error",emsg}
                           });
                       } else {
                           protocol.setBody(ctx.ctx);
                       }
                       if (!cloud_ms->getNetwork()->sendMessage(host,port,protocol)) {
                           if (logger) logger->error("send message to {}:{} failed",host,port);
                       }
                    }
                }
            }
        )
    );
}
