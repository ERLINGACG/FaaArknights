project(FaaArknights)

set(FAA_ARKNIGHTS_SOURCES
        faa_arknights_main.cpp
)
add_executable(FaaArknights ${FAA_ARKNIGHTS_SOURCES})
target_include_directories(FaaArknights PUBLIC ${FAA_ARKNIGHTS_INCLUDE_DIR})
target_link_libraries(FaaArknights      PUBLIC FaaArknightsCore)


if (BUILD_TEST)
    add_subdirectory(test)
endif()
