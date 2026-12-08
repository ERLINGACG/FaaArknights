project(FaaArknightsTest)



function(faa_arknights_input_test )
    add_executable(FaaArknightsInputTest faa_arknights_input_test.cpp)
    target_include_directories(FaaArknightsInputTest PUBLIC ${FAA_ARKNIGHTS_INCLUDE_DIR})
    target_link_directories(FaaArknightsInputTest    PUBLIC ${FAA_SDK_LIB_DIR})
    target_link_libraries  (FaaArknightsInputTest    PUBLIC FaaCore FaaCloud FaaArknightsCore)
endfunction()


function(faa_arknights_ocr_test )
    add_executable(FaaArknightsOcrTest faa_arknights_ocr_test.cpp)
    target_include_directories(FaaArknightsOcrTest PUBLIC ${FAA_ARKNIGHTS_INCLUDE_DIR})
    target_link_directories(FaaArknightsOcrTest    PUBLIC ${FAA_SDK_LIB_DIR})
    target_link_libraries  (FaaArknightsOcrTest    PUBLIC FaaCore FaaCloud FaaArknightsCore)
endfunction()

function(faa_arknights_lua_test )
    add_executable(FaaArknightsLuaTest request/faa_ark_lua_req_test.cpp)
    target_include_directories(FaaArknightsLuaTest PUBLIC ${FAA_ARKNIGHTS_INCLUDE_DIR})
    target_link_directories(FaaArknightsLuaTest    PUBLIC ${FAA_SDK_LIB_DIR})
    target_link_libraries  (FaaArknightsLuaTest    PUBLIC FaaCore FaaCloud FaaArknightsCore)
endfunction()

function(faa_arknights_mixf_test )
    add_executable(FaaArknightsMixformerTest request/faa_ark_mixf_req_test.cpp)
    target_include_directories(FaaArknightsMixformerTest PUBLIC ${FAA_ARKNIGHTS_INCLUDE_DIR})
    target_link_directories(FaaArknightsMixformerTest    PUBLIC ${FAA_SDK_LIB_DIR})
    target_link_libraries  (FaaArknightsMixformerTest    PUBLIC FaaCore FaaCloud FaaArknightsCore)
endfunction()

faa_arknights_mixf_test()
faa_arknights_ocr_test()
faa_arknights_input_test()
faa_arknights_lua_test()
