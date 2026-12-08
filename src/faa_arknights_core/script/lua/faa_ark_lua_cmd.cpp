//
// Created by HP on 2026/11/30.
//
#include <faa_cloud/command/faa_cloud_cmd_utils.h>

#include "faa_arknights_core/script/lua/faa_ark_lua.h"
#include "faa_arknights_core/script/lua/faa_ark_lua_names.h"
using faa::arknights::script::lua::FaaArknightsLua;
using faa::script::lua::FaaLuaState::FREE;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::script::lua::data::kFaaArkLuaPath;
using faa::common::ilogger::FaaIlogger;



void pushLuaPath(FaaArknightsLua* lua, FaaIlogger* logger, const std::string& lua_path) {
    FaaCloudProtocol protocol;
    protocol.setBody(
       {
              {kFaaArkLuaPath,lua_path}
          }
    );
    lua->push(protocol);
}

void pushLuaNameAndGroup(FaaArknightsLua* lua, FaaIlogger* logger, const std::string& group, const std::string& name) {
    if (name.empty()) {
        logger->error("FaaArknightsMs pushLuaName error: name is empty");
        return;
    }
    auto path = lua->query(logger, group, name);
    if (path.empty()) {
        logger->error("FaaArknightsMs pushLuaName error: name not found");
        return;
    }
    logger->info("name: {} | path: {}", name, path);
    pushLuaPath(lua, logger, path);
}

void ls_grp(FaaArknightsLua* lua, FaaIlogger* logger){
    auto groups = lua->queryGroups(logger);
    logger->info("======groups: {} ============", groups.size());
    for (const auto& group : groups) {
        logger->info("group: {}", group);
    }
}
void ls_grp_name(FaaArknightsLua* lua, FaaIlogger* logger, const std::string& group){
    if (group.empty()){
        logger->error("FaaArknightsMs ls_grp_name error: group is empty");
        return;
    }
    auto names = lua->queryNames(logger, group);
    logger->info("======names: {} ============", names.size());
    for (const auto& name : names) {
        logger->info("name: {}", name);
    }
}
enum LuaCmdType {
    LS,
    LS_P,
    RUN
};
void FaaArknightsLua::addLuaCmd(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    cloud_ms->addCmd(kFaaArkLuaCmd,[this,cloud_ms](const std::string& line) {

            auto* logger = cloud_ms->getLogger();
            const auto tokens = cloud::command::utils::decode_cmd_token(line);
            if (tokens.size() < 2) {
                logger->error("FaaArknightsMs addLuaCmd error: not lua param");
                return;
            }

            int index = 0;
            std::string group;
            std::string name;
            LuaCmdType cmd_type = LS;
            for (const auto& item : tokens) {

                if (item == kFaaArkLuaRunCmd){
                    cmd_type = RUN;
                }
                if (item == kFaaArkLuaListCmd){
                    if (index + 1 >= tokens.size()) {
                        cmd_type = LS;
                        break;
                    }
                    cmd_type = LS_P;
                }
                if (item == kFaaArkLuaNameCmd) {
                    if (index + 1 >= tokens.size()) {
                        logger->error("FaaArknightsMs addLuaCmd error: not name param");
                        return;
                    }
                    name = tokens[index+1];
                }
                if (item == kFaaArkLuaGroupCmd) {
                    if (index + 1 >= tokens.size()) {
                        logger->error("FaaArknightsMs addLuaCmd error: not group param");
                        return;
                    }
                    group = tokens[index+1];
                }
                index++;
            }
            switch (cmd_type){
                case LS:
                    ls_grp(this, logger);
                    break;
                case LS_P:
                    ls_grp_name(this, logger, group);
                    break;
                case RUN:
                    pushLuaNameAndGroup(this, logger, group, name);
                    break;
            }

        }
    );
}