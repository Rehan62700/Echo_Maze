#include "imgui.h"
#include <cstdio>
#include <cstdarg>

// Global state
static char g_context_memory[256]; // Dummy memory for ImGuiContext pointer
static ImGuiIO g_io;
static ImDrawData g_draw_data;
static bool g_frame_active = false;

namespace ImGui {

ImGuiContext* CreateContext(void* shared_font_atlas) {
    (void)shared_font_atlas;
    return (ImGuiContext*)g_context_memory;
}

void DestroyContext(ImGuiContext* ctx) {
    (void)ctx;
}

ImGuiIO& GetIO() {
    return g_io;
}

void NewFrame() {
    g_frame_active = true;
}

void Render() {
    g_frame_active = false;
}

ImDrawData* GetDrawData() {
    return &g_draw_data;
}

void StyleColorsDark(void* dst) {
    (void)dst;
}

bool Begin(const char* name, bool* p_open, int flags) {
    (void)name; (void)p_open; (void)flags;
    return true;
}

void End() {
}

void SetNextWindowPos(const ImVec2& pos, int cond) {
    (void)pos; (void)cond;
}

void Text(const char* fmt, ...) {
    if (!g_frame_active) return;
    
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

bool Button(const char* label) {
    (void)label;
    return false; // Never pressed in stub
}

const char* GetVersion() {
    return "1.0.0-stub";
}

} // namespace ImGui