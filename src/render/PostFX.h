#pragma once
class PostFX {
public:
    PostFX() = default;
    ~PostFX() = default;
    void init(int w, int h);
    void beginScene();
    void endScene();
    void apply();
private:
    // minimal stub: you can implement FBOs and blur here
};
