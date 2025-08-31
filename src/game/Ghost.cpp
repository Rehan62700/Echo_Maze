#include "Ghost.h"
#include "../render/SpriteBatch.h"

Ghost::Ghost(){ pos = {100,100}; }
void Ghost::update(float dt){ (void)dt; /* TODO: pathfind */ }
void Ghost::render(SpriteBatch& batch){
    batch.drawQuad(pos.x,pos.y,18,18,{0.8f,0.2f,0.2f,1.0f});
}
void Ghost::setPos(float x,float y){ pos.x=x; pos.y=y; }
