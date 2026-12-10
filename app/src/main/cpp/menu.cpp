#include "imgui.h"
#include <android/log.h>

extern bool espEnabled;
extern bool triggerBotEnabled;
extern bool isMenuOpen;

void DrawMenu() {
    if (!isMenuOpen) return;

    // Menü boyutunu ve başlangıç pozisyonunu ayarla
    ImGui::SetNextWindowSize(ImVec2(400, 300), ImGuiCond_FirstUseEver);
    
    // Menüyü oluştur
    ImGui::Begin("Standoff 2 Mod Menu", &isMenuOpen, ImGuiWindowFlags_NoCollapse);
    
    ImGui::Text("Special Forces Group 2");
    ImGui::Separator();

    // ESP Ayarı
    ImGui::Checkbox("ESP (Wallhack)", &espEnabled);
    ImGui::SameLine();
    ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "(Bypass Aktif)");

    // TriggerBot Ayarı
    ImGui::Checkbox("TriggerBot", &triggerBotEnabled);
    
    ImGui::Separator();
    ImGui::Text("Status: Undetected");
    ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Made by Null");

    ImGui::End();
}
