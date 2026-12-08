//
// Created by HP on 2026/11/30.
//

#ifndef FAAARKNIGHTS_FAA_ARK_LUA_NAMES_H
#define FAAARKNIGHTS_FAA_ARK_LUA_NAMES_H
#include <string>

namespace faa::arknights::script::lua {
   inline  const std::string kFaaArkLuaCmd       = "lua";
   inline  const std::string kFaaArkLuaRunCmd    = "-r";
   inline  const std::string kFaaArkLuaPathCmd   = "-p";
   inline  const std::string kFaaArkLuaListCmd   = "-ls";
   inline  const std::string kFaaArkLuaGroupCmd  = "-g";
   inline  const std::string kFaaArkLuaNameCmd   = "-n";

}

namespace faa::arknights::script::lua {
   inline  const std::string kFaaArkLuaThreadName = "lua_worker";
}

namespace  faa::arknights::script::lua::data {
       inline  const std::string kFaaArkLuaArgs   = "args";
       inline  const std::string kFaaArkLuaPath   = "lua_path";
};

namespace  faa::arknights::script::lua::oper {

       // inline  const std::string_view kFaaArkLuaGetAllOper = "lua_get_all_oper";
       constexpr std::string_view kFaaArkLuaGetGroups = "lua_get_groups";
       constexpr std::string_view kFaaArkLuaGetNames   = "lua_get_names";
       constexpr std::string_view kFaaArkLuaRunOper    = "lua_run";
}
#endif //FAAARKNIGHTS_FAA_ARK_LUA_NAMES_H
