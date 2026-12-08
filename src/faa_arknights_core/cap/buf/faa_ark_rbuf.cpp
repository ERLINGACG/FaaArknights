//
// Created by HP on 2026/11/30.
//
#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/cap/buf/faa_ark_img_buffer.h"
using faa::arknights::cap::buffer::FaaArknightsImgRBuf;
using faa::core::frame::FaaMat;
FaaArknightsImgRBuf::FaaArknightsImgRBuf(cloud::ms::FaaCloudBaseMs* cloud_ms) {
    this->buffer = std::make_shared<core::resources::FaaMatRingBuffer>();
    this->addBufCmd(cloud_ms);
}

std::pair<int, int> FaaArknightsImgRBuf::getImgResolution() const
{
    auto mat = FaaMat();
    if (!this->buffer->latest(mat))
    {
        return {0,0};
    }
    return {mat.col(),mat.row()};
}