#pragma once
#include <glad/glad.h>
#include <string>

struct GLDevice {
    static void init();
    static GLuint compileShader(GLenum type, const std::string& src);
    static GLuint linkProgram(GLuint vs, GLuint fs);
};
