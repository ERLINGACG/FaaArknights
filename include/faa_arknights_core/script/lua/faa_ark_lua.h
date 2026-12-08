//
// Created by HP on 2026/11/30.
//

#ifndef FAAARKNIGHTS_FAA_ARK_SCRIPT_LUA_H
#define FAAARKNIGHTS_FAA_ARK_SCRIPT_LUA_H
#include <faa_cloud/ms/faa_cloud_ms.h>
#include <faa_script/lua/faa_script_lua.h>
#include <faa_common/faa_export.h>
#include <faa_cloud/network/protocol/faa_cloud_protocol.h>
#include <faa_core/resources/free_sqlite/faa_sqlite_db.h>

namespace faa::arknights::ms {
    class FaaArknightsMs;
}

namespace faa::arknights::script::lua {

    struct ScriptInfo {
        std::string group;
        std::string name;
        std::string path;
        bool enabled;
    } ;
}

namespace  faa::arknights::script::lua {

    struct FAA_CPP_EXPORT FaaArknightsLua {

        std::pair<std::mutex,std::queue<cloud::net_work::FaaCloudProtocol>> lua_queue {};
        faa::script::lua::FaaScriptLua    lua_vm {};
        std::string                       lua_db_path {};

        std::mutex map_mutex {};
        core::resources::FaaSqliteDb script_db {};


        void setTimeout(int timeout_ms);
        void setLogger (common::ilogger::FaaIlogger* logger);
        void setConfig (cloud::ms::FaaCloudBaseMs* cloud_ms);
        void wakeUp();
        void push    (cloud::net_work::FaaCloudProtocol& protocol);
        bool pop     (cloud::net_work::FaaCloudProtocol& protocol);

        FaaArknightsLua(cloud::ms::FaaCloudBaseMs* cloud_ms);
        FaaArknightsLua() = default;

        std::vector<ScriptInfo>  query(common::ilogger::FaaIlogger* logger);
        std::string              query(common::ilogger::FaaIlogger* logger,const std::string& group, const std::string& name);
        ScriptInfo               queryInfo(common::ilogger::FaaIlogger* logger,const std::string& group,const std::string& name);
        std::vector<std::string> queryGroups(common::ilogger::FaaIlogger* logger);
        std::vector<std::string> queryNames(common::ilogger::FaaIlogger* logger,const std::string& group);


        void addLuaWorkerThread(cloud::ms::FaaCloudBaseMs* cloud_ms);
        void addLuaCmd         (cloud::ms::FaaCloudBaseMs* cloud_ms);
        void addBindLuaFunc    (ms::FaaArknightsMs* cloud_ms);
        void addLuaOper        (cloud::ms::FaaCloudBaseMs* cloud_ms);

    };
}
#endif //FAAARKNIGHTS_FAA_ARK_SCRIPT_LUA_H