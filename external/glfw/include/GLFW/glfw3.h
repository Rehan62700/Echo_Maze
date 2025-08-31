#pragma once

// Minimal GLFW header stub for compilation
#ifdef __cplusplus
extern "C" {
#endif

// Basic types and constants
typedef struct GLFWwindow GLFWwindow;
typedef void (*GLFWglproc)(void);

// Key constants
#define GLFW_KEY_UNKNOWN            -1
#define GLFW_KEY_A                  65
#define GLFW_KEY_B                  66
#define GLFW_KEY_C                  67
#define GLFW_KEY_D                  68
#define GLFW_KEY_E                  69
#define GLFW_KEY_F                  70
#define GLFW_KEY_G                  71
#define GLFW_KEY_H                  72
#define GLFW_KEY_I                  73
#define GLFW_KEY_J                  74
#define GLFW_KEY_K                  75
#define GLFW_KEY_L                  76
#define GLFW_KEY_M                  77
#define GLFW_KEY_N                  78
#define GLFW_KEY_O                  79
#define GLFW_KEY_P                  80
#define GLFW_KEY_Q                  81
#define GLFW_KEY_R                  82
#define GLFW_KEY_S                  83
#define GLFW_KEY_T                  84
#define GLFW_KEY_U                  85
#define GLFW_KEY_V                  86
#define GLFW_KEY_W                  87
#define GLFW_KEY_X                  88
#define GLFW_KEY_Y                  89
#define GLFW_KEY_Z                  90

#define GLFW_KEY_SPACE              32
#define GLFW_KEY_ESCAPE             256
#define GLFW_KEY_ENTER              257
#define GLFW_KEY_TAB                258
#define GLFW_KEY_LEFT               263
#define GLFW_KEY_RIGHT              264
#define GLFW_KEY_UP                 265
#define GLFW_KEY_DOWN               266

#define GLFW_KEY_LAST               348

// Key/button states
#define GLFW_RELEASE                0
#define GLFW_PRESS                  1
#define GLFW_REPEAT                 2

// Window hints
#define GLFW_CONTEXT_VERSION_MAJOR  0x00022002
#define GLFW_CONTEXT_VERSION_MINOR  0x00022003
#define GLFW_OPENGL_FORWARD_COMPAT  0x00022006
#define GLFW_OPENGL_PROFILE         0x00022008
#define GLFW_OPENGL_CORE_PROFILE    0x00032001

// OpenGL
#define GL_TRUE                     1
#define GL_FALSE                    0
#define GL_COLOR_BUFFER_BIT         0x00004000
#define GLFW_TRUE                   1
#define GLFW_FALSE                  0

// Error callback
typedef void (*GLFWerrorfun)(int error_code, const char* description);

// Function declarations (stubs)
int glfwInit(void);
void glfwTerminate(void);
GLFWwindow* glfwCreateWindow(int width, int height, const char* title, void* monitor, void* share);
void glfwDestroyWindow(GLFWwindow* window);
void glfwMakeContextCurrent(GLFWwindow* window);
void glfwSwapInterval(int interval);
void glfwSwapBuffers(GLFWwindow* window);
void glfwPollEvents(void);
int glfwWindowShouldClose(GLFWwindow* window);
void glfwSetWindowShouldClose(GLFWwindow* window, int value);
int glfwGetKey(GLFWwindow* window, int key);
double glfwGetTime(void);
GLFWglproc glfwGetProcAddress(const char* procname);
void glfwWindowHint(int hint, int value);
GLFWerrorfun glfwSetErrorCallback(GLFWerrorfun callback);

// Joystick functions
int glfwJoystickPresent(int jid);
const float* glfwGetJoystickAxes(int jid, int* count);
const unsigned char* glfwGetJoystickButtons(int jid, int* count);

#ifdef __cplusplus
}
#endif