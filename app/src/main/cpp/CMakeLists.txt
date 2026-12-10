cmake_minimum_required(VERSION 3.18.1)
project("modmenu")

add_library(
        modmenu
        SHARED
        main.cpp
        menu.cpp
)

# Android log ve diğer gerekli kütüphaneleri bağla
find_library(
        log-lib
        log
)

# OpenGL ES kütüphanesi (İmGui ve ESP çizimleri için gerekli)
find_library(
        GLESv2-lib
        GLESv2
)

target_link_libraries(
        modmenu
        ${log-lib}
        ${GLESv2-lib}
        android
        EGL
)
