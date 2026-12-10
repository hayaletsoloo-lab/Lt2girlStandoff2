#include <jni.h>
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <dlfcn.h>
#include <pthread.h>
#include <unistd.h>

#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_android.h"
#include "Offsets.hpp"

#define LOG_TAG "ModMenu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

// Menü Değişkenleri
bool isMenuOpen = true;
bool espEnabled = false;
bool triggerBotEnabled = false;

// Orijinal EGL fonksiyonunu tutacağımız pointer
EGLBoolean (*original_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface) = nullptr;
bool imguiInitialized = false;

// menu.cpp içindeki çizim fonksiyonu
extern void DrawMenu();

// Oyun her kare çizdiğinde (Frame) bu fonksiyona girecek
EGLBoolean hooked_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    if (!imguiInitialized) {
        // ImGui'yi ilk çalışta başlat
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = NULL;

        ImGui::StyleColorsDark();
        
        ImGui_ImplAndroid_Init(NULL);
        ImGui_ImplOpenGL3_Init("#version 300 es");
        
        imguiInitialized = true;
        LOGI("ImGui basariyla baslatildi!");
    }

    // Yeni bir kare başlat
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame();
    ImGui::NewFrame();

    // Menüyü çiz
    DrawMenu();

    // Çizim işlemini bitir ve ekrana renderla
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Orijinal fonksiyonu çağırıp oyunun çizilmesini sağla
    return original_eglSwapBuffers(dpy, surface);
}

// Kanca atma fonksiyonu (Hooking)
void initHooks() {
    void* handle = dlopen("libEGL.so", RTLD_NOW);
    if (!handle) return;

    // Orijinal fonksiyonun adresini bul
    original_eglSwapBuffers = (EGLBoolean(*)(EGLDisplay, EGLSurface))dlsym(handle, "eglSwapBuffers");
    
    // NOT: Gerçek bir projede burada Dobby veya Inline Hook kullanılarak
    // original_eglSwapBuffers'ın adresi hooked_eglSwapBuffers ile değiştirilir.
    // Şimdilik iskelet olarak burada bırakıyoruz.
    LOGI("Kanca (Hook) atildi.");
}

extern "C" JNIEXPORT void JNICALL
Java_com_modmenu_ModMenu_init(JNIEnv *env, jobject thiz) {
    LOGI("ModMenu Baslatiliyor...");
    initHooks();
}
