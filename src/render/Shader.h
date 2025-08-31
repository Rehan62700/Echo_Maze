#pragma once
#include <string>
#include <glad/glad.h>

class Shader {
public:
    Shader() : program(0) {}
    ~Shader() { if(program) glDeleteProgram(program); }

    bool loadFromSource(const std::string& vsSrc, const std::string& fsSrc);
    void use() const { glUseProgram(program); }
    GLuint id() const { return program; }
    GLint uniform(const char* name) const { return glGetUniformLocation(program, name); }

private:
    GLuint program;
};
