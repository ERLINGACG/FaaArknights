//
// Created by HP on 2026/11/22.
//

#ifndef FAAARKNIGHTS_FAA_ARK_WGC_STATUS_H
#define FAAARKNIGHTS_FAA_ARK_WGC_STATUS_H
namespace faa::arknights::status::cap {

    enum class WgcStatus {
        WAIT,       // 等待打开
        READY,      // 就绪
        OPEN,       // 打开
        YIELD,      // 等待
        RESET,      // 重置
    };

}
#endif //FAAARKNIGHTS_FAA_ARK_WGC_STATUS_H