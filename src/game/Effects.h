#pragma once
#include <glm/glm.hpp>

struct Effects {
    static void screenShake(float intensity);
    static glm::vec2 getShakeOffset();
    static void update(float dt);
private:
    static glm::vec2 shake;
};
