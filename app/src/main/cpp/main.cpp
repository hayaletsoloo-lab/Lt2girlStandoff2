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
#include "shadowhook.h" // Dobby yerine ShadowHook
#include "Offsets.hpp"

#define LOG_TAG "ModMenu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

bool isMenuOpen = true;
bool espEnabled = false;
bool triggerBotEnabled = false;

EGLBoolean (*original_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface) = nullptr;
bool imguiInitialized = false;

extern void DrawMenu();

EGLBoolean hooked_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    if (!imguiInitialized) {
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

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame();
    ImGui::NewFrame();

    DrawMenu();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    return original_eglSwapBuffers(dpy, surface);
}

void initHooks() {
    // ShadowHook hook atmadan once init edilmek zorunda
    int init_result = shadowhook_init(SHADOWHOOK_MODE_SHARED, false);
    if (init_result != 0) {
        LOGI("shadowhook_init basarisiz: %d - %s", init_result, shadowhook_to_errmsg(init_result));
        return;
    }

    void* handle = dlopen("libEGL.so", RTLD_NOW);
    if (!handle) {
        LOGI("libEGL.so bulunamadi!");
        return;
    }

    void* swapBuffersAddr = dlsym(handle, "eglSwapBuffers");
    if (swapBuffersAddr) {
        // shadowhook_hook_func_addr stub (void*) dondurur, basarisizsa NULL
        void* stub = shadowhook_hook_func_addr(
            swapBuffersAddr,
            (void*)hooked_eglSwapBuffers,
            (void**)&original_eglSwapBuffers
        );

        if (stub != nullptr) {
            LOGI("ShadowHook Hook basariyla atildi!");
        } else {
            int err = shadowhook_get_errno();
            LOGI("ShadowHook Hook atilamadi! Hata kodu: %d - %s", err, shadowhook_to_errmsg(err));
        }
    } else {
        LOGI("eglSwapBuffers adresi bulunamadi!");
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_modmenu_ModMenu_init(JNIEnv *env, jobject thiz) {
    LOGI("ModMenu Baslatiliyor...");
    initHooks();
}
