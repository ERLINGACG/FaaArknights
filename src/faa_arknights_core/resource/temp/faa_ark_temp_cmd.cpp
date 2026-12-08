//
// Created by HP on 2026/12/5.
//
#include "faa_arknights_core/resource/temp/faa_ark_temp_res.h"
#include "faa_arknights_core/resource/temp/faa_ark_temp_names.h"
#include <faa_common/ilogger/faa_ilogger.h>
#include <faa_cloud/command/faa_cloud_cmd_utils.h>
using faa::arknights::resource::temp::FaaArknightsTempResource;
using faa::common::ilogger::FaaIlogger;
using namespace faa::arknights::resource::temp::cmd;

void ls_a(const FaaArknightsTempResource* temp_resource,FaaIlogger* logger) {
    for (auto& i : temp_resource->getTempResources()->listGroupNames()) {
        // logger->info("group name : {}",i);
        for (auto& j : temp_resource->getTempResources()->listNames(i)) {
            logger->info("get all to g: {}  | n : {}",i,j);
        }
    }
}
void ls_g(const FaaArknightsTempResource* temp_resource,FaaIlogger* logger,const std::string& group_name) {
    auto names = temp_resource->getTempResources()->listNames(group_name);
    if (names.empty()){
        logger->error("group name : {} not found",group_name);
    }
    for (auto& i : names) {
        logger->info("g: {}  | n : {}",group_name,i);
    }
}

void ls_n(
    const FaaArknightsTempResource* temp_resource,
    FaaIlogger* logger,
    const std::string& group_name,
    const std::string& item_name,
    bool is_show_all = false
) {
    if (is_show_all){
        auto mat = faa::core::frame::FaaMat();
        temp_resource->getTempResources()->query(group_name,item_name,mat,logger);
        if (mat.empty()){
            logger->error("item name : {} not found , img is empty",item_name);
        }else{
            logger->info("find to item name : {}  | img is {} x {}",item_name,mat.col(),mat.row());
            if (!mat.show(0)){
                logger->info("show img close");
                return;
            }
        }
        return;
    }
    auto names = temp_resource->getTempResources()->listNames(group_name);
    if (names.empty()){
        logger->error("group name : {} not found",group_name);
    }
    for (auto& i : names) {
        if (i == item_name){
            logger->info("find to g: {}  | n : {}",group_name,i);
            return;
        }
    }
    logger->error("item name : {} not found",item_name);
}
struct TempArgs {
    bool list = false;
    bool show = false;
    std::optional<std::string> group;
    std::optional<std::string> name;
};


void FaaArknightsTempResource::addTempCmd(cloud::ms::FaaCloudBaseMs* arknights_ms) const {

    arknights_ms->addCmd(kFaaArkTempCmdName,[this,arknights_ms](const std::string& line) {

        auto* logger   = arknights_ms->getLogger();
        auto tokens = cloud::command::utils::decode_cmd_token(line);
        TempArgs a;
        for (size_t i = 1; i < tokens.size(); ) {
            const auto& t = tokens[i];
            if      (t == kFaaArkTempLs)      { a.list = true; ++i; }
            else if (t == kFaaArkTempShow)    { a.show = true; ++i; }
            else if (t == kFaaArkTempGetGName) {
                if (i + 1 >= tokens.size()) { logger->error("-g requires value"); return; }
                a.group = tokens[i + 1]; i += 2;
            }
            else if (t == kFaaArkTempGetName) {
                if (i + 1 >= tokens.size()) { logger->error("-n requires value"); return; }
                a.name = tokens[i + 1]; i += 2;
            }
            else { logger->error("unknown token: " + t); return; }
        }

        // 2) 语义校验
        if (!a.list) {
            if (a.group || a.name || a.show) {
                logger->error("-g/-n/-s only valid with -ls"); return;
            }
            // 裸 /temp 的行为：是全量 ls_a 还是报错，看你惯例
            return;
        }
        if (a.name && !a.group) { logger->error("-n requires -g"); return; }
        if (a.show && !a.name)  { logger->error("-s requires -n"); return; }

        // 3) 分发：用 optional 表达「是否提供」
        if (!a.group) { ls_a(this, logger); return; }
        if (!a.name)  { ls_g(this, logger, *a.group); return; }
        ls_n(this, logger, *a.group, *a.name, a.show);
    });
}