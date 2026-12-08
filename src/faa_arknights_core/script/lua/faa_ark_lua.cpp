//
// Created by HP on 2026/11/30.
//
#include <fstream>
#include "faa_arknights_core/script/lua/faa_ark_lua.h"
using faa::arknights::script::lua::FaaArknightsLua;
using faa::script::lua::FaaLuaState::FREE;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::script::lua::ScriptInfo;

void FaaArknightsLua::setLogger(common::ilogger::FaaIlogger* logger) {
    this->lua_vm.setLogger(logger);
}

void FaaArknightsLua::setConfig(cloud::ms::FaaCloudBaseMs* cloud_ms)
{
    auto logger = cloud_ms->getLogger();
    const auto& lua_cfg = cloud_ms->getConfig().value("lua", nlohmann::json::object());
    const auto& cfg     = lua_cfg.value("script", nlohmann::json::object());
    this->lua_db_path                    = cfg.value("lua_db", "");
    if (this->lua_db_path.empty()) {
        if (logger) logger->error("lua db path is empty");
        return;
    }

    if (!this->script_db.open(this->lua_db_path, logger)) {
        if (logger) logger->warn("open script db failed, path: {}", this->lua_db_path);
    }
}

void FaaArknightsLua::setTimeout(const int timeout_ms) {
    this->lua_vm.setTimeout(std::chrono::milliseconds(timeout_ms));
}

void FaaArknightsLua::wakeUp() {
    this->lua_vm.setState(FREE);
}



void FaaArknightsLua::push(FaaCloudProtocol& protocol) {
    std::lock_guard lock(this->lua_queue.first);
    this->lua_queue.second.push(std::move(protocol));
}

bool FaaArknightsLua::pop(FaaCloudProtocol& protocol) {
    std::lock_guard lock(this->lua_queue.first);
    if (this->lua_queue.second.empty()) {
        return false;
    }
    protocol = std::move(this->lua_queue.second.front());
    this->lua_queue.second.pop();
    return true;
}

FaaArknightsLua::FaaArknightsLua(cloud::ms::FaaCloudBaseMs* cloud_ms) {

    this->setLogger (cloud_ms->getLogger());
    this->addLuaCmd (cloud_ms);
    this->addLuaOper(cloud_ms);
}

std::vector<ScriptInfo> FaaArknightsLua::query(common::ilogger::FaaIlogger* logger)
{
    std::vector<ScriptInfo> infos;
    auto stmt = script_db.prepare("SELECT grp, name, path, enabled FROM lua_scripts;");
    while (stmt.step()) {
        auto group    = stmt.columnText(0);   // 第 0 列 group
        auto name    = stmt.columnText(1);   // 第 0 列 name
        auto path    = stmt.columnText(2);   // 第 1 列 path
        auto enabled = stmt.columnInt(3);    // 第 2 列 enabled
        if (logger) logger->debug("group = {}, name = {}, path = {}, enabled = {}", group, name, path, enabled);
        auto info = ScriptInfo{
            group, name, path, static_cast<bool>(enabled)
        };
        infos.push_back(info);
    }
    return infos;
}

std::string FaaArknightsLua::query(common::ilogger::FaaIlogger* logger,const std::string& group, const std::string& name)
{
    auto stmt = script_db.prepare("SELECT path FROM lua_scripts WHERE grp = ? AND name = ?");
    stmt.bindText(1, group);
    stmt.bindText(2, name);
    if (stmt.step()) {
        return stmt.columnText(0);
    }
    if (logger) logger->warn("query failed");
    return "";
}

ScriptInfo FaaArknightsLua::queryInfo(common::ilogger::FaaIlogger* logger, const std::string& group,const std::string& name)
{
    auto stmt = script_db.prepare("SELECT grp, name, path, enabled FROM lua_scripts WHERE grp = ? AND name = ?");
    stmt.bindText(1, group);
    stmt.bindText(2, name);
    if (stmt.step()) {
        return ScriptInfo{
            stmt.columnText(0),                // 第 0 列 group
            stmt.columnText(1),                     // 第 1 列 name
            stmt.columnText(2),                      // 第 2 列 path
            static_cast<bool>(stmt.columnInt(3))     // 第 3 列 enabled
        };
    }
    if (logger) logger->warn("queryInfo failed, group = {}, name = {}", group, name);
    return {};   // 返回空结构体
}

std::vector<std::string> FaaArknightsLua::queryGroups(common::ilogger::FaaIlogger* logger)
{
    std::vector<std::string> groups;
    auto stmt = script_db.prepare("SELECT DISTINCT grp FROM lua_scripts;");
    while (stmt.step()) {
        groups.push_back(stmt.columnText(0));
    }
    return groups;
}

std::vector<std::string> FaaArknightsLua::queryNames(common::ilogger::FaaIlogger* logger, const std::string& group)
{
    std::vector<std::string> names;
    auto stmt = script_db.prepare("SELECT name FROM lua_scripts WHERE grp = ?");
    stmt.bindText(1, group);
    while (stmt.step()) {
        names.push_back(stmt.columnText(0));
    }
    return names;
}

