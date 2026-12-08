//
// Created by HP on 2026/11/30.
//
#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/cap/buf/faa_ark_img_buffer.h"
#include "faa_arknights_core/cap/buf/faa_ark_img_buf_names.h"
using faa::arknights::cap::buffer::FaaArknightsImgRBuf;

void FaaArknightsImgRBuf::addBufCmd(cloud::ms::FaaCloudBaseMs* cloud_ms) {

        cloud_ms->addCmd(kFaaArkImgShowCmd,[this, cloud_ms](const std::string& line) {
            auto* logger = cloud_ms->getLogger();
            this->status = ImgShowStatus::OPEN;
            logger->info("Show img show status open");
        });
}
