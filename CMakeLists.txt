cmake_minimum_required(VERSION 3.16)

# VitaSDK toolchain must be selected before project().
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    if(DEFINED ENV{VITASDK})
        set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "VitaSDK toolchain")
    else()
        message(FATAL_ERROR "Set VITASDK or pass -DCMAKE_TOOLCHAIN_FILE=<VITASDK>/share/vita.toolchain.cmake")
    endif()
endif()

project(fable_vita C)

if(NOT DEFINED ENV{VITASDK})
    message(FATAL_ERROR "VITASDK environment variable must point to the VitaSDK installation")
endif()

include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(VITA_APP_NAME "Fable Vita")
set(VITA_TITLEID "FBLV00001")
set(VITA_VERSION "01.08")

add_executable(\${PROJECT_NAME}
    src/main.c
    src/fvt_mesh.c
    src/fvt_texture.c
)

target_compile_options(\${PROJECT_NAME} PRIVATE
    -g
    -Wall
    -Wextra
    -Wpedantic
    -Wformat=2
)

# vitaGL maps the OpenGL ES-style drawing calls to the Vita's SceGxm GPU.
# Libraries follow the upstream vitaGL VBO sample link requirements.
# Keep the link order aligned with the upstream vitaGL draw_elements sample.
target_link_libraries(\${PROJECT_NAME} PRIVATE
    vitaGL
    stdc++
    c
    SceCommonDialog_stub
    m
    SceGxm_stub
    SceDisplay_stub
    mathneon
    SceAppMgr_stub
    vitashark
    SceShaccCgExt
    taihen_stub
    SceShaccCg_stub
    SceKernelDmacMgr_stub
)

vita_create_self(\${PROJECT_NAME}.self \${PROJECT_NAME})
vita_create_vpk(\${PROJECT_NAME}.vpk \${VITA_TITLEID} \${PROJECT_NAME}.self
    VERSION \${VITA_VERSION}
    NAME \${VITA_APP_NAME}
)
