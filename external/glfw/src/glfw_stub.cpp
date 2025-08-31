#include "GLFW/glfw3.h"
#include <cstdio>
#include <cstring>
#include <chrono>

// Global state
static bool g_initialized = false;
static char g_window_stub_memory[64]; // Dummy memory for window pointer
static bool g_window_should_close = false;
static bool g_keys[GLFW_KEY_LAST + 1] = {false};
static auto g_start_time = std::chrono::steady_clock::now();

// Error callback
static GLFWerrorfun g_error_callback = nullptr;

int glfwInit(void) {
    g_initialized = true;
    return GL_TRUE;
}

void glfwTerminate(void) {
    g_initialized = false;
}

GLFWwindow* glfwCreateWindow(int width, int height, const char* title, void* monitor, void* share) {
    (void)width; (void)height; (void)title; (void)monitor; (void)share;
    if (!g_initialized) return nullptr;
    return (GLFWwindow*)g_window_stub_memory;
}

void glfwDestroyWindow(GLFWwindow* window) {
    (void)window;
}

void glfwMakeContextCurrent(GLFWwindow* window) {
    (void)window;
}

void glfwSwapInterval(int interval) {
    (void)interval;
}

void glfwSwapBuffers(GLFWwindow* window) {
    (void)window;
}

void glfwPollEvents(void) {
    // Stub - in real implementation would poll OS events
}

int glfwWindowShouldClose(GLFWwindow* window) {
    (void)window;
    return g_window_should_close ? GL_TRUE : GL_FALSE;
}

void glfwSetWindowShouldClose(GLFWwindow* window, int value) {
    (void)window;
    g_window_should_close = (value != GL_FALSE);
}

int glfwGetKey(GLFWwindow* window, int key) {
    (void)window;
    if (key < 0 || key > GLFW_KEY_LAST) return GLFW_RELEASE;
    return g_keys[key] ? GLFW_PRESS : GLFW_RELEASE;
}

double glfwGetTime(void) {
    auto now = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now - g_start_time);
    return duration.count() / 1000000.0;
}

GLFWglproc glfwGetProcAddress(const char* procname) {
    (void)procname;
    return nullptr; // Stub
}

void glfwWindowHint(int hint, int value) {
    (void)hint; (void)value;
}

GLFWerrorfun glfwSetErrorCallback(GLFWerrorfun callback) {
    GLFWerrorfun old = g_error_callback;
    g_error_callback = callback;
    return old;
}

int glfwJoystickPresent(int jid) {
    (void)jid;
    return GL_FALSE; // No joysticks in stub
}

const float* glfwGetJoystickAxes(int jid, int* count) {
    (void)jid;
    if (count) *count = 0;
    return nullptr;
}

const unsigned char* glfwGetJoystickButtons(int jid, int* count) {
    (void)jid;
    if (count) *count = 0;
    return nullptr;
}