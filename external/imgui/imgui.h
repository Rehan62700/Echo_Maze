#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// ImGui context and basic structures
struct ImGuiContext;
struct ImDrawData;
struct ImGuiIO;
struct GLFWwindow;

// ImVec2 structure
struct ImVec2 {
    float x, y;
    ImVec2() : x(0.0f), y(0.0f) {}
    ImVec2(float x_, float y_) : x(x_), y(y_) {}
};

// Window flags
enum ImGuiWindowFlags_ {
    ImGuiWindowFlags_None = 0,
    ImGuiWindowFlags_NoTitleBar = 1 << 0,
    ImGuiWindowFlags_NoResize = 1 << 1,
    ImGuiWindowFlags_AlwaysAutoResize = 1 << 15
};

namespace ImGui {
    // Core functions
    ImGuiContext* CreateContext(void* shared_font_atlas = nullptr);
    void DestroyContext(ImGuiContext* ctx = nullptr);
    ImGuiIO& GetIO();
    
    // Frame management
    void NewFrame();
    void Render();
    ImDrawData* GetDrawData();
    
    // Style
    void StyleColorsDark(void* dst = nullptr);
    
    // Windows
    bool Begin(const char* name, bool* p_open = nullptr, int flags = 0);
    void End();
    void SetNextWindowPos(const ImVec2& pos, int cond = 0);
    
    // Widgets
    void Text(const char* fmt, ...);
    bool Button(const char* label);
    
    // Version check
    const char* GetVersion();
}

// ImGuiIO structure
struct ImGuiIO {
    float Framerate;
    
    ImGuiIO() : Framerate(60.0f) {}
};

// ImDrawData structure
struct ImDrawData {
    bool Valid;
    int CmdListsCount;
    int TotalIdxCount;
    int TotalVtxCount;
    
    ImDrawData() : Valid(false), CmdListsCount(0), TotalIdxCount(0), TotalVtxCount(0) {}
};

// Version check macro
#define IMGUI_CHECKVERSION() ImGui::GetVersion()

#ifdef __cplusplus
}
#endif