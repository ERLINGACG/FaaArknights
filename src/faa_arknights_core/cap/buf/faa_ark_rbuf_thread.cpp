//
// Created by HP on 2026/11/30.
//

#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/cap/buf/faa_ark_img_buffer.h"
#include "faa_arknights_core/cap/buf/faa_ark_img_buf_names.h"
using faa::arknights::cap::buffer::FaaArknightsImgRBuf;

void FaaArknightsImgRBuf::addBufShowThread(cloud::ms::FaaCloudBaseMs* cloud_ms) {

  cloud_ms->addThread(kFaaArkImgShowThread,std::thread([this,cloud_ms] ()
        {
              while (true) {
                   if (!cloud_ms->isRunning()) {
                       break;
                   }
                   auto mat = core::frame::FaaMat();
                   if (!this->buffer->latest(mat)) {
                       std::this_thread::sleep_for(std::chrono::milliseconds(1));
                       continue;
                   }
                   if (this->status == ImgShowStatus::OPEN) {
                       if (!mat.show(1)) {
                           this->status = ImgShowStatus::CLOSE;
                       }
                   }
               }
               std::this_thread::sleep_for(std::chrono::milliseconds(1));
          }
          )
    );
}

