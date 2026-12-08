//
// Created by HP on 2026/12/1.
//

#include "faa_arknights_core/ms/faa_arknights_ms.h"
#include "faa_arknights_core/script/lua/faa_ark_lua.h"
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_kb.h"
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_mixf.h"
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_mos.h"
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_ocr.h"
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_rbuf.h"
#include "faa_arknights_core/script/lua/bind/faa_ark_lua_bind_temp_res.h"

using faa::arknights::script::lua::FaaArknightsLua;
using faa::script::lua::FaaLuaState::FREE;
using faa::cloud::net_work::FaaCloudProtocol;
using faa::arknights::ms::FaaArknightsMs;
using faa::script::lua::FaaScriptLuaCtx;
using faa::script::lua::bind::bindKeyBoardFunc;
using faa::script::lua::bind::bindMouseFunc;
using faa::script::lua::bind::bindOcrFunc;
using faa::script::lua::bind::bindMixformerV2Func;
using faa::script::lua::bind::bindRBufFunc;
using faa::script::lua::bind::bindTempResFunc;

void FaaArknightsLua::addBindLuaFunc(FaaArknightsMs* cloud_ms) {
    bindKeyBoardFunc    (cloud_ms,this);
    bindMouseFunc       (cloud_ms,this);
    bindOcrFunc         (cloud_ms,this);
    bindMixformerV2Func (cloud_ms,this);
    bindRBufFunc        (cloud_ms,this);
    bindTempResFunc     (cloud_ms,this);
}