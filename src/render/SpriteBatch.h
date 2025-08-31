#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

struct SpriteVertex {
    glm::vec2 pos;
    glm::vec2 uv;
    glm::vec4 color;
};

class SpriteBatch {
public:
    SpriteBatch();
    ~SpriteBatch();
    void init();
    void begin();
    void drawQuad(float x,float y,float w,float h, const glm::vec4& color, float u0=0,float v0=0,float u1=1,float v1=1);
    void flush(); // draws all
private:
    GLuint vao=0,vbo=0;
    std::vector<SpriteVertex> buffer;
};
