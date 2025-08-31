#pragma once
#include <string>
#include <glad/glad.h>

class Texture {
public:
    Texture();
    ~Texture();
    bool loadFromFile(const std::string& path);
    void bind(int unit = 0) const;
    GLuint id() const { return tex; }
private:
    GLuint tex;
};
