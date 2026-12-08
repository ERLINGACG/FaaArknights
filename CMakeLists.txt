cmake_minimum_required(VERSION 4.1)
project(FaaArknights)
set(CMAKE_CXX_STANDARD 23)
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /utf-8")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /utf-8")
endif()

set(FAA_SDK_INCLUDE_DIR  CACHE PATH "Path to FAA SDK include directory")
set(FAA_SDK_LIB_DIR  CACHE PATH "Path to FAA SDK lib directory")
message("===========FAA SDK===================")
message("FAA SDK Include Directory: ${FAA_SDK_INCLUDE_DIR}")
message("FAA SDK Lib Directory: ${FAA_SDK_LIB_DIR}")
message("===========FAA SDK===================")

set(BUILD_TEST BOOL "Build test" ON)
message("Build test: ${BUILD_TEST}")

set(FAA_ARKNIGHTS_INCLUDE_DIR
        ${FAA_SDK_INCLUDE_DIR}
        ${CMAKE_SOURCE_DIR}/include
)


add_subdirectory(src/faa_arknights)
add_subdirectory(src/faa_arknights_core)