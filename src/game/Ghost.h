#pragma once
#include <glm/glm.hpp>

class Ghost {
public:
    Ghost();
    void update(float dt);
    void render(class SpriteBatch& batch);
    void setPos(float x,float y);
private:
    glm::vec2 pos;
};
