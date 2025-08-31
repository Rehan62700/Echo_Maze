#include "Effects.h"
#include <cmath>
glm::vec2 Effects::shake = {0,0};
void Effects::screenShake(float intensity){ shake = {intensity, intensity}; }
glm::vec2 Effects::getShakeOffset(){ return shake; }
void Effects::update(float dt){
    shake *= std::pow(0.9f, dt*60.0f);
    if(std::abs(shake.x) < 0.01f) shake = {0,0};
}
