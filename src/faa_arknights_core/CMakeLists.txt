project(FaaArknightsCore)

set(FAA_ARKNIGHTS_CAP_SOURCES
        cap/wgc/faa_ark_wgc.cpp
        cap/wgc/faa_ark_wgc_cmd.cpp
        cap/wgc/faa_ark_wgc_thread.cpp
        cap/wgc/faa_ark_wgc_oper.cpp
)
set(FAA_ARKNIGHTS_MAT_BUFFER_SOURCES


        cap/buf/faa_ark_rbuf.cpp
        cap/buf/faa_ark_rbuf_cmd.cpp
        cap/buf/faa_ark_rbuf_thread.cpp
)

set(FAA_ARKNIGHTS_KEYBOARD_SOURCES

        input/keyboard/faa_ark_keyboard.cpp
        input/keyboard/faa_ark_keyboard_cmd.cpp
        input/keyboard/faa_ark_keyboard_oper.cpp
)

set(FAA_ARKNIGHTS_MOUSE_SOURCES
#        ms/input/mouse/faa_ark_ms_mouse_oper.cpp
#        ms/input/mouse/faa_ark_ms_mouse_cmd.cpp

        input/mouse/faa_ark_mouse.cpp
        input/mouse/faa_ark_mouse_cmd.cpp
        input/mouse/faa_ark_mouse_oper.cpp
)

set(FAA_ARKNIGHTS_INPUT_RESET
#        ms/input/reset/faa_ark_ms_input_reset.cpp
)
set(FAA_ARKNIGHTS_MS_SOURCES
        ms/faa_arknights_ms.cpp
        ms/utils/faa_ark_ms_sync_send.cpp
        ms/utils/faa_ark_ms_check_cap.cpp
)

set(FAA_ARKNIGHTS_OCR_SOURCES
        dnn/ocr/faa_ark_ocr.cpp
        dnn/ocr/faa_ark_ocr_cmd.cpp
        dnn/ocr/faa_ark_ocr_init.cpp
        dnn/ocr/faa_ark_ocr_run.cpp
        dnn/ocr/faa_ark_ocr_oper.cpp

)
set(FAA_ARKNIGHTS_SCRIPT_SOURCES

        script/lua/faa_ark_lua.cpp
        script/lua/faa_ark_lua_cmd.cpp
        script/lua/faa_ark_lua_thread.cpp
        script/lua/faa_ark_lua_bind.cpp
        script/lua/faa_ark_lua_oper.cpp

#       ========lua=========
        script/lua/keyboard/faa_ark_lua_bind_kb.cpp
        script/lua/mouse/faa_ark_lua_bind_mos.cpp
        script/lua/ocr/faa_ark_lua_bind_ocr.cpp
        script/lua/mixformer/faa_ark_bind_mixformer_v2.cpp
        script/lua/rbuf/faa_ark_lua_bind_rbuf.cpp
        script/lua/temp_res/faa_ark_lua_bind_temp_res.cpp
)

set(FAA_ARKNIGHTS_TEMP_SOURCES
       resource/temp/faa_ark_temp_cmd.cpp
       resource/temp/faa_ark_temp_res.cpp
)
set(FAA_ARKNIGHTS_MIXFORMER_V2_SOURCES
        dnn/mixformer/faa_ark_mixformer_v2.cpp
        dnn/mixformer/faa_ark_mixformer_v2_cmd.cpp
        dnn/mixformer/faa_ark_mixformer_v2_run.cpp
        dnn/mixformer/faa_ark_mixformer_v2_oper.cpp
)

set(FAA_ARKNIGHTS_CORE_SOURCES
        ${FAA_ARKNIGHTS_CAP_SOURCES}
        ${FAA_ARKNIGHTS_MAT_BUFFER_SOURCES}
        ${FAA_ARKNIGHTS_MS_SOURCES}
        ${FAA_ARKNIGHTS_KEYBOARD_SOURCES}
        ${FAA_ARKNIGHTS_MOUSE_SOURCES}
        ${FAA_ARKNIGHTS_INPUT_RESET}
        ${FAA_ARKNIGHTS_OCR_SOURCES}
        ${FAA_ARKNIGHTS_SCRIPT_SOURCES}
        ${FAA_ARKNIGHTS_TEMP_SOURCES}
        ${FAA_ARKNIGHTS_MIXFORMER_V2_SOURCES}
)
add_library(FaaArknightsCore SHARED ${FAA_ARKNIGHTS_CORE_SOURCES})
target_include_directories(FaaArknightsCore PUBLIC ${FAA_ARKNIGHTS_INCLUDE_DIR})
target_link_directories(FaaArknightsCore    PUBLIC ${FAA_SDK_LIB_DIR})
target_link_libraries(FaaArknightsCore      PUBLIC FaaCore FaaCloud  FaaScriptLua)