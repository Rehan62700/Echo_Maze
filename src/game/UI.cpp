#include "UI.h"
#include <imgui.h>

namespace game {
void UI::renderHUD(){
    ImGui::SetNextWindowPos({10,10});
    ImGui::Begin("HUD", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("EchoMaze - demo HUD");
    ImGui::End();
}
}
