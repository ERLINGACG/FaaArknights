//
// Created by HP on 2026/12/4.
//

#ifndef FAAARKNIGHTS_UTILS_H
#define FAAARKNIGHTS_UTILS_H
#include <faa_common/faa_export.h>
#include "faa_arknights_ms.h"
namespace  faa::arknights::ms::utils{

    void FAA_CPP_EXPORT sync_send (cloud::ms::FaaCloudBaseMs* cloud_ms,cloud::net_work::FaaCloudProtocol& protocol,std::function<void()> func);

}

namespace faa::arknights::ms::utils {

    bool FAA_CPP_EXPORT check_and_cap_init(FaaArknightsMs* cloud_ms);

}
#endif //FAAARKNIGHTS_UTILS_H