#include "SpriteBatch.h"
#include <iostream>
#include <cstddef>

SpriteBatch::SpriteBatch(){}
SpriteBatch::~SpriteBatch(){ if(vbo) glDeleteBuffers(1,&vbo); if(vao) glDeleteVertexArrays(1,&vao); }

void SpriteBatch::init(){
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 1024*64, nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(SpriteVertex),(void*)offsetof(SpriteVertex,pos));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(SpriteVertex),(void*)offsetof(SpriteVertex,uv));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2,4,GL_FLOAT,GL_FALSE,sizeof(SpriteVertex),(void*)offsetof(SpriteVertex,color));
    glBindVertexArray(0);
}

void SpriteBatch::begin(){ buffer.clear(); }

void SpriteBatch::drawQuad(float x,float y,float w,float h,const glm::vec4& color,float u0,float v0,float u1,float v1){
    // two triangles
    SpriteVertex a{{x,y},{u0,v0},color};
    SpriteVertex b{{x+w,y},{u1,v0},color};
    SpriteVertex c{{x+w,y+h},{u1,v1},color};
    SpriteVertex d{{x,y+h},{u0,v1},color};
    buffer.push_back(a); buffer.push_back(b); buffer.push_back(c);
    buffer.push_back(a); buffer.push_back(c); buffer.push_back(d);
}

void SpriteBatch::flush(){
    if(buffer.empty()) return;
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, buffer.size()*sizeof(SpriteVertex), buffer.data());
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)buffer.size());
    glBindVertexArray(0);
}
