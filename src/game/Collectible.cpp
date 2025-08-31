#include "Collectible.h"
#include "../render/SpriteBatch.h"

void Collectible::render(SpriteBatch& b){
    if(!active) return;
    b.drawQuad(pos.x,pos.y,8,8,{1.0f,0.8f,0.2f,1.0f});
}
