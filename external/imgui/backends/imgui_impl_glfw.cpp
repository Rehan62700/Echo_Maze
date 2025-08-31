#include "imgui_impl_glfw.h"
#include "../imgui.h"
#include <GLFW/glfw3.h>

bool ImGui_ImplGlfw_InitForOpenGL(GLFWwindow* window, bool install_callbacks) {
    (void)window; (void)install_callbacks;
    return true;
}

void ImGui_ImplGlfw_Shutdown() {
}

void ImGui_ImplGlfw_NewFrame() {
}