//
// Created by HP on 2026/12/4.
//

#include <faa_cloud/command/faa_cloud_cmd_utils.h>

#include "faa_arknights_core/ms/faa_arknights_ms.h"
#include "faa_arknights_core/ms/faa_ark_ms_utils.h"
#include "faa_arknights_core/script/lua/faa_ark_lua.h"
#include "faa_arknights_core/script/lua/faa_ark_lua_names.h"
using faa::arknights::script::lua::FaaArknightsLua;
using faa::script::lua::FaaLuaState::FREE;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::script::lua::data::kFaaArkLuaPath;
using faa::arknights::script::lua::data::kFaaArkLuaArgs;
using faa::arknights::script::lua::oper::kFaaArkLuaRunOper;

using faa::common::ilogger::FaaIlogger;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::script::lua::data::kFaaArkLuaPath;

void FaaArknightsLua::addLuaOper(cloud::ms::FaaCloudBaseMs* cloud_ms) {

     cloud_ms->addOperator(oper::kFaaArkLuaGetGroups.data(),[this,cloud_ms](FaaCloudProtocol& protocol){

         ms::utils::sync_send(cloud_ms,protocol,[this,cloud_ms,&protocol](){

              auto* logger    = cloud_ms->getLogger();
              auto groups                 = this->queryGroups(logger);
              protocol.setBody({{"result",groups}});

         });
     });
     cloud_ms->addOperator(
         oper::kFaaArkLuaGetNames.data(),[this,cloud_ms](FaaCloudProtocol& protocol){

         ms::utils::sync_send(cloud_ms,protocol,[this,cloud_ms,&protocol](){

              auto* logger    = cloud_ms->getLogger();
              auto group          = protocol.getBody().body.value("group","");
              auto names   = this->queryNames(logger,group);
              protocol.setBody({{"result",names}});

         });
     });

     cloud_ms->addOperator(kFaaArkLuaRunOper.data(),[this,cloud_ms](FaaCloudProtocol& protocol){
         auto* logger    = cloud_ms->getLogger();
         auto name           = protocol.getBody().body.value("name","");
         auto group          = protocol.getBody().body.value("group","");
         auto agrs                 = protocol.getBody().body.value("agrs",nlohmann::json::object());
         auto info                 = this->queryInfo(logger, group, name);
         if (!info.enabled){
             ms::utils::sync_send(cloud_ms,protocol,[&protocol]()
             {
                  auto json = nlohmann::json::object();
                  json["error"] = "lua not enabled or not found";
                  protocol.setBody(json);
             });
             return;
         }
         protocol.setBody({
             {kFaaArkLuaPath,info.path},
             {kFaaArkLuaArgs,agrs}
         });
         this->push(protocol);
     });
}
