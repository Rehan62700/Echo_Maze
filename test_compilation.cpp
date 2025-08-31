#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <imgui.h>

int main() {
    // Test GLFW
    if (!glfwInit()) {
        return -1;
    }
    
    // Test GLM
    glm::vec2 v(1.0f, 2.0f);
    glm::vec4 color(1.0f, 0.0f, 0.0f, 1.0f);
    
    // Test GLAD
    gladLoadGLLoader(nullptr);
    
    // Test ImGui
    ImGui::CreateContext();
    
    glfwTerminate();
    return 0;
}