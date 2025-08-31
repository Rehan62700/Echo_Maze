#include "Shader.h"
#include "GLDevice.h"
#include <iostream>

bool Shader::loadFromSource(const std::string& vsSrc, const std::string& fsSrc){
    GLuint vs = GLDevice::compileShader(GL_VERTEX_SHADER, vsSrc);
    GLuint fs = GLDevice::compileShader(GL_FRAGMENT_SHADER, fsSrc);
    if(!vs || !fs) return false;
    program = GLDevice::linkProgram(vs, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return program != 0;
}
