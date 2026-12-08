//
// Created by HP on 2026/11/30.
//

#ifndef FAAARKNIGHTS_FAA_ARK_IMG_BUFFER_H
#define FAAARKNIGHTS_FAA_ARK_IMG_BUFFER_H
#include <faa_core/resources/mat_buffer/faa_mat_ring_buffer.h>
#include <faa_common/faa_export.h>

namespace  faa::arknights::cap::buffer {

    enum class ImgShowStatus {
        OPEN,
        CLOSE,
    };

}

namespace  faa::arknights::cap::buffer {

    struct FAA_CPP_EXPORT FaaArknightsImgRBuf {

        std::shared_ptr<core::resources::FaaMatRingBuffer> buffer {};
        std::atomic<ImgShowStatus> status {ImgShowStatus::CLOSE};


        explicit FaaArknightsImgRBuf(cloud::ms::FaaCloudBaseMs* cloud_ms);
        auto& getBuffer() { return buffer; }

        void addBufCmd(cloud::ms::FaaCloudBaseMs* cloud_ms);
        void addBufShowThread(cloud::ms::FaaCloudBaseMs* cloud_ms);
        std::pair<int,int> getImgResolution() const;
    };
}
#endif //FAAARKNIGHTS_FAA_ARK_IMG_BUFFER_H