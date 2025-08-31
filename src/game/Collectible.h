#pragma once
#include <glm/glm.hpp>

struct Collectible {
    glm::vec2 pos;
    bool active = true;
    int value = 10;
    void render(class SpriteBatch& b);
};
