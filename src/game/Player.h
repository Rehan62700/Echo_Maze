#pragma once
#include <glm/glm.hpp>
#include "../platform/Input.h"

enum class Dir { None = -1, Left = 0, Right = 1, Up = 2, Down = 3 };

// Actor structure as specified in design document section 5
struct Actor {
    int cellX = 0, cellY = 0;        // authoritative grid position
    glm::vec2 subPos{0, 0};          // fractional position for interpolation
    Dir dir = Dir::None;             // current direction
    Dir nextDir = Dir::None;         // buffered next direction
    float speed = 5.0f;              // cells per second
    int state = 0;                   // general state variable
};

class Player {
public:
    static Player& instance();
    void init();
    void update(float dt);
    void render(class SpriteBatch& batch, float alpha = 0.0f);
    void debugUI();
    
    // Grid movement interface
    void tryTurn(Dir direction);
    bool canMoveTo(int x, int y) const;
    glm::vec2 getInterpolatedPosition(float alpha) const;
    
    // Accessors
    int getCellX() const { return actor.cellX; }
    int getCellY() const { return actor.cellY; }
    int getScore() const { return score; }
    int getLives() const { return lives; }
    
private:
    Player() = default;
    Actor actor;
    glm::vec2 previousPos{0, 0};     // for interpolation
    
    // Game state
    int lives = 3;
    int score = 0;
    
    // Movement state
    float moveProgress = 0.0f;       // 0.0 to 1.0 progress through current cell
    bool isMoving = false;
    
    void handleInput();
    void updateMovement(float dt);
    void snapToGrid();
    glm::vec2 cellToWorldPos(int cellX, int cellY) const;
};
