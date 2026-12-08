//
// Created by HP on 2026/11/22.
//

#ifndef FAAARKNIGHTS_FAA_ARKNIGHTS_MS_H
#define FAAARKNIGHTS_FAA_ARKNIGHTS_MS_H
#include <faa_common/faa_export.h>
#include <faa_cloud/ms/faa_cloud_ms.h>

#include "faa_arknights_core/cap/buf/faa_ark_img_buffer.h"
#include "faa_arknights_core/cap/wgc/faa_ark_wgc.h"
#include "faa_arknights_core/dnn/ocr/faa_ark_ocr.h"
#include "faa_arknights_core/input/faa_ark_keyboard_input.h"
#include "faa_arknights_core/input/faa_ark_mouse_input.h"
#include "faa_arknights_core/resource/temp/faa_ark_temp_res.h"
#include "faa_arknights_core/script/lua/faa_ark_lua.h"
#include "faa_arknights_core/dnn/mixformerv2/faa_ark_mixformer_v2.h"

namespace  faa::arknights::ms {

    class FAA_CPP_EXPORT FaaArknightsMs : public cloud::ms::FaaCloudBaseMs {



        input::keyboard::FaaArknightsKeyboard keyboard {this};
        input::mouse::FaaArknightsMouse       mouse    {this};

        resource::temp::FaaArknightsTempResource temp_res {this};
        cap::buffer::FaaArknightsImgRBuf rbuf  {this};
        cap::wgc::FaaArknightsWgc        wgc  {this};

        dnn::mixformerv2::FaaArknightsMixformerV2 mixformer_v2  {this};
        dnn::ocr::FaaArknightsOcr        ocr  {this};
        script::lua::FaaArknightsLua     lua  {this};


    protected:
        //========加载所有模块============= //
        void addAllCmd();
        void addAllThread();
        void addAllOper();


    public:

        FaaArknightsMs();
        void setConfig(const nlohmann::json& config);
        bool start();

        auto& getMouseInput()      { return mouse;   }
        auto& getKeyBoardInput() { return keyboard;}
        auto& getOcr()                { return ocr;     }
        auto& getMixformerV2() { return mixformer_v2;}
        auto& getRbuf()           { return rbuf;    }
        auto& getTempRes()   { return temp_res;  }
        #ifdef _WIN32
        auto& getWgc()               { return wgc;     }
        #endif



    };


}
#endif //FAAARKNIGHTS_FAA_ARKNIGHTS_MS_H