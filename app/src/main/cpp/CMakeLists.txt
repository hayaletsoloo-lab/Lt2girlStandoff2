cmake_minimum_required(VERSION 3.18.1)
project("modmenu")

# ImGui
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

# ShadowHook (İşte Doğru Yol: ShadowHook/shadowhook)
set(SHADOWHOOK_DIR ${CMAKE_CURRENT_SOURCE_DIR}/ShadowHook)
add_subdirectory(${SHADOWHOOK_DIR}/shadowhook shadowhook_build)

# Header dosyalarını bağla
target_include_directories(modmenu PRIVATE ${SHADOWHOOK_DIR}/shadowhook/src)

add_library(modmenu SHARED main.cpp menu.cpp)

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
