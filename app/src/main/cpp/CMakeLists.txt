cmake_minimum_required(VERSION 3.18.1)
project("modmenu")

# ImGui (workflow cpp/imgui altina clone ediyor)
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/imgui)
add_library( imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
    ${IMGUI_DIR}/backends/imgui_impl_android.cpp
)
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)

# ShadowHook (workflow cpp/ShadowHook altina clone ediyor).
# Kutuphanenin CMakeLists.txt dosyasi repo kokunde degil, shadowhook/src/main/cpp icinde.
set(SHADOWHOOK_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/ShadowHook/shadowhook/src/main/cpp)
if(NOT EXISTS ${SHADOWHOOK_ROOT}/CMakeLists.txt)
    message(FATAL_ERROR "ShadowHook CMakeLists.txt bulunamadi: ${SHADOWHOOK_ROOT}")
endif()
add_subdirectory(${SHADOWHOOK_ROOT} shadowhook_build)

# ShadowHook kendi CMake'inde -Werror + -Weverything kullaniyor. Yeni NDK clang'i
# (declaration-after-statement, unsafe-buffer-usage) yuzunden bunlari hata sayiyor.
# Bu satirlar CMake'in ekledigi bayraklardan SONRA geldigi icin onlari ezer.
target_compile_options(shadowhook PRIVATE -w -Wno-error)
if(TARGET shadowhook_nothing)
    target_compile_options(shadowhook_nothing PRIVATE -w -Wno-error)
endif()

# Yeni lld, version script'te tanimsiz sembol (arm32 glue) gorunce hata veriyor.
# arm64 build'de bu semboller yok, o yuzden bu kontrolu kapatiyoruz.
target_link_options(shadowhook PRIVATE -Wl,--undefined-version)

add_library(modmenu SHARED main.cpp menu.cpp)

# target_include_directories, add_library(modmenu) satirindan SONRA olmak zorunda
target_include_directories(modmenu PRIVATE ${SHADOWHOOK_ROOT}/include)

find_library(log-lib log)
find_library(GLESv2-lib GLESv2)
find_library(android-lib android)
find_library(EGL-lib EGL)

target_link_libraries(
        modmenu
        imgui
        shadowhook
        ${log-lib}
        ${GLESv2-lib}
        ${android-lib}
        ${EGL-lib}
        GLESv3
        dl
)
