file(GLOB_RECURSE APP_LAYER_SRCS
    ../../../app/*.c
    ../../../app/*.cpp
)

set(APP_LAYER_INCS
    ../../../app
)

file(GLOB_RECURSE HAL_SRCS
    ./hal_unitcam_s3_5mp/*.c
    ./hal_unitcam_s3_5mp/*.cpp
)

idf_component_register(SRCS "app_main.cpp" ${APP_LAYER_SRCS} ${HAL_SRCS}
                    INCLUDE_DIRS "." ${APP_LAYER_INCS})
