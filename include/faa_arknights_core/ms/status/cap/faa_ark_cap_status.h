//
// Created by HP on 2026/11/23.
//

#ifndef FAAARKNIGHTS_FAA_ARK_CAP_STATUS_H
#define FAAARKNIGHTS_FAA_ARK_CAP_STATUS_H
#include <atomic>
#include "faa_ark_wgc_status.h"
namespace  faa::arknights::status::cap {

    struct FaaArkCapStatus {
       std::atomic<WgcStatus> wgc_status{WgcStatus::WAIT};
    };
}
#endif //FAAARKNIGHTS_FAA_ARK_CAP_STATUS_H