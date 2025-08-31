#include "App.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include "../render/GLDevice.h"
#include "../core/Time.h"
#include "../game/Game.h"
#include "Input.h"

struct App::Impl {
    GLFWwindow* window = nullptr;
    core::Time* time = nullptr;
    game::Game* game = nullptr;
    bool running = true;
};

App::App(): p(new Impl) {}
App::~App(){
    if(p->game) delete p->game;
    if(p->time) delete p->time;
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    if(p->window) glfwDestroyWindow(p->window);
    glfwTerminate();
}

static void glfw_error_callback(int error, const char* desc){
    fprintf(stderr, "GLFW Error %d: %s\n", error, desc);
}

bool App::init(){
    glfwSetErrorCallback(glfw_error_callback);
    if(!glfwInit()) return false;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
#if __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    p->window = glfwCreateWindow(1024, 768, "EchoMaze - Skeleton", nullptr, nullptr);
    if(!p->window) return false;
    glfwMakeContextCurrent(p->window);
    glfwSwapInterval(1);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cerr << "Failed to initialize GLAD\n";
        return false;
    }
    // Setup ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(p->window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    ImGui::StyleColorsDark();

    // Time and game
    p->time = new core::Time();
    p->game = new game::Game();
    
    // Initialize Input system
    Input::instance().init(p->window);
    
    if(!p->game->init()) return false;

    return true;
}

void App::run(){
    const double FIXED_DT = 1.0/60.0;  // logic tick
    double accumulator = 0.0;
    double lastTime = glfwGetTime();
    
    while(!glfwWindowShouldClose(p->window)){
        // Process OS events & input -> update input state
        glfwPollEvents();
        Input::instance().update();
        
        // Handle ESC to quit using the new input system
        if(Input::instance().isActionPressed(GameAction::Pause)){
            glfwSetWindowShouldClose(p->window, GLFW_TRUE);
        }
        
        double current = glfwGetTime();
        double frameDt = current - lastTime;
        
        // Clamp frameDt to avoid huge accumulation (e.g., after breakpoint)
        frameDt = std::min(frameDt, 0.25);
        lastTime = current;
        accumulator += frameDt;

        while(accumulator >= FIXED_DT){
            p->game->update((float)FIXED_DT);  // deterministic step
            accumulator -= FIXED_DT;
        }
        
        float alpha = (float)(accumulator / FIXED_DT);  // interpolation alpha
        
        // Render
        glClearColor(0.03f, 0.03f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        p->game->render(alpha);  // interpolate visuals between previous and current state

        // ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        p->game->renderDebugUI();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(p->window);
    }
}

int main() {
    App app;
    if (!app.init()) {
        std::cerr << "Failed to initialize application" << std::endl;
        return -1;
    }
    
    std::cout << "EchoMaze starting..." << std::endl;
    app.run();
    std::cout << "EchoMaze shutting down." << std::endl;
    
    return 0;
}
