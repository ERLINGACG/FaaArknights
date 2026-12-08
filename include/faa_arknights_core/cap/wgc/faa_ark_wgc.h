//
// Created by HP on 2026/11/30.
//

#ifndef FAAARKNIGHTS_FAA_ARK_WGC_H
#define FAAARKNIGHTS_FAA_ARK_WGC_H
#include <atomic>
#include <faa_cloud/ms/faa_cloud_ms.h>
#include <faa_core/cap/wgc_cap/faa_wgc_cap.h>
#include <faa_core/resources/mat_buffer/faa_mat_ring_buffer.h>
#include <faa_common/faa_export.h>

namespace  faa::arknights::cap::wgc {

      enum class WgcCapState {
            WAIT,
            READY,
            STRAT
      } ;
}

namespace  faa::arknights::cap::wgc {

      struct FAA_CPP_EXPORT FaaArknightsWgc {

            std::atomic<WgcCapState> state;
            std::mutex mutex {};
            std::unique_ptr<core::cap::wgc::FaaWindowCapture>  cap_str;
            std::shared_ptr<core::resources::FaaMatRingBuffer> buffer {};

            FaaArknightsWgc(cloud::ms::FaaCloudBaseMs* cloud_ms);

            void setBuffer(std::shared_ptr<core::resources::FaaMatRingBuffer>& buffer);
            void addWgcCmd   (cloud::ms::FaaCloudBaseMs* cloud_ms);
            void addWgcThread(cloud::ms::FaaCloudBaseMs* cloud_ms);
            void addWgcOper  (cloud::ms::FaaCloudBaseMs* cloud_ms);

            bool init      (common::ilogger::FaaIlogger* logger,const std::string& target);
            bool reset     (common::ilogger::FaaIlogger* logger,const std::string& target);
            bool push      () ;
            bool isRunning () const { return (state == WgcCapState::READY); };


      } ;
}
#endif //FAAARKNIGHTS_FAA_ARK_WGC_H