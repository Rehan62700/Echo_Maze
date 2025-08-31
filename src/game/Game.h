#pragma once

namespace game {
class Game {
public:
    Game() = default;
    ~Game() = default;
    bool init();
    void update(float dt);
    void render(float alpha = 0.0f);  // alpha for interpolation
    void renderDebugUI();
    void reset();  // restart game states
};
}
