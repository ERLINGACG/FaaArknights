//
// Created by HP on 2026/12/5.
//

#ifndef FAAARKNIGHTS_FAA_ARK_TEMP_RES
#define FAAARKNIGHTS_FAA_ARK_TEMP_RES
#include <faa_core/resources/mat_sqlite/faa_mat_sqlite_res.h>
#include <mutex>
#include <faa_cloud/ms/faa_cloud_ms.h>
#include <faa_common/faa_export.h>
namespace faa::arknights::resource::temp {

    class FAA_CPP_EXPORT FaaArknightsTempResource {

        std::mutex mtx;
        std::shared_ptr<core::resources::FaaMatSqliteResources> temp_resources;
    public:
        explicit FaaArknightsTempResource(cloud::ms::FaaCloudBaseMs* arknights_ms);

        void setConfig        (const nlohmann::json& config, common::ilogger::FaaIlogger* logger) const;
        void addTempCmd       (cloud::ms::FaaCloudBaseMs* arknights_ms) const;


        [[nodiscard]] auto& getTempResources() const { return temp_resources; }






    };
}
#endif //FAAARKNIGHTS_FAA_ARK_TEMP_RES