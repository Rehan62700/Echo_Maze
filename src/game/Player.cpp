#include "Player.h"
#include "../render/SpriteBatch.h"
#include "../core/Config.h"
#include "../platform/Input.h"
#include "Maze.h"
#include <imgui.h>
#include <algorithm>

Player& Player::instance() { 
    static Player p; 
    return p; 
}

void Player::init() {
    Config& cfg = Config::instance();
    
    // Initialize at spawn position (find spawn cell in maze)
    actor.cellX = 1;
    actor.cellY = 1;
    actor.subPos = glm::vec2(0, 0);
    actor.dir = Dir::None;
    actor.nextDir = Dir::None;
    actor.speed = cfg.playerSpeedCellsPerSec;
    actor.state = 0;
    
    moveProgress = 0.0f;
    isMoving = false;
    previousPos = cellToWorldPos(actor.cellX, actor.cellY);
    
    lives = 3;
    score = 0;
}

void Player::update(float dt) {
    // Store previous position for interpolation
    previousPos = cellToWorldPos(actor.cellX, actor.cellY) + actor.subPos;
    
    handleInput();
    updateMovement(dt);
}

void Player::handleInput() {
    Input& input = Input::instance();
    
    // Buffered input - queue next direction change
    if (input.isActionPressed(GameAction::MoveLeft)) {
        tryTurn(Dir::Left);
    }
    else if (input.isActionPressed(GameAction::MoveRight)) {
        tryTurn(Dir::Right);
    }
    else if (input.isActionPressed(GameAction::MoveUp)) {
        tryTurn(Dir::Up);
    }
    else if (input.isActionPressed(GameAction::MoveDown)) {
        tryTurn(Dir::Down);
    }
}

void Player::tryTurn(Dir direction) {
    // Buffer the direction change
    actor.nextDir = direction;
    
    // If not currently moving, try to start moving immediately
    if (!isMoving) {
        int nextX = actor.cellX;
        int nextY = actor.cellY;
        
        switch (direction) {
            case Dir::Left:  nextX--; break;
            case Dir::Right: nextX++; break;
            case Dir::Up:    nextY--; break;
            case Dir::Down:  nextY++; break;
            case Dir::None:  break;
        }
        
        if (canMoveTo(nextX, nextY)) {
            actor.dir = direction;
            actor.nextDir = Dir::None;
            isMoving = true;
            moveProgress = 0.0f;
        }
    }
}

bool Player::canMoveTo(int x, int y) const {
    Cell cell = Maze::instance().at(x, y);
    return cell == Cell::Empty || cell == Cell::Orb || cell == Cell::PowerOrb || cell == Cell::Spawn;
}

void Player::updateMovement(float dt) {
    if (!isMoving) return;
    
    Config& cfg = Config::instance();
    float moveSpeed = cfg.playerSpeedCellsPerSec;
    
    // Update movement progress
    moveProgress += moveSpeed * dt;
    
    if (moveProgress >= 1.0f) {
        // Completed movement to next cell
        moveProgress = 0.0f;
        
        // Apply the movement
        switch (actor.dir) {
            case Dir::Left:  actor.cellX--; break;
            case Dir::Right: actor.cellX++; break;
            case Dir::Up:    actor.cellY--; break;
            case Dir::Down:  actor.cellY++; break;
            case Dir::None:  break;
        }
        
        // Reset sub position
        actor.subPos = glm::vec2(0, 0);
        
        // Check for collectibles
        Cell currentCell = Maze::instance().at(actor.cellX, actor.cellY);
        if (currentCell == Cell::Orb) {
            score += 10;
            Maze::instance().set(actor.cellX, actor.cellY, Cell::Empty);
        }
        else if (currentCell == Cell::PowerOrb) {
            score += 50;
            Maze::instance().set(actor.cellX, actor.cellY, Cell::Empty);
        }
        
        // Try to apply buffered direction change
        if (actor.nextDir != Dir::None) {
            int nextX = actor.cellX;
            int nextY = actor.cellY;
            
            switch (actor.nextDir) {
                case Dir::Left:  nextX--; break;
                case Dir::Right: nextX++; break;
                case Dir::Up:    nextY--; break;
                case Dir::Down:  nextY++; break;
                case Dir::None:  break;
            }
            
            if (canMoveTo(nextX, nextY)) {
                actor.dir = actor.nextDir;
                actor.nextDir = Dir::None;
                moveProgress = 0.0f;
                // Continue moving
            } else {
                // Try to continue in current direction
                switch (actor.dir) {
                    case Dir::Left:  nextX = actor.cellX - 1; nextY = actor.cellY; break;
                    case Dir::Right: nextX = actor.cellX + 1; nextY = actor.cellY; break;
                    case Dir::Up:    nextX = actor.cellX; nextY = actor.cellY - 1; break;
                    case Dir::Down:  nextX = actor.cellX; nextY = actor.cellY + 1; break;
                    case Dir::None:  nextX = actor.cellX; nextY = actor.cellY; break;
                }
                
                if (!canMoveTo(nextX, nextY)) {
                    // Stop movement
                    isMoving = false;
                    actor.dir = Dir::None;
                }
            }
        } else {
            // Continue in current direction if possible
            int nextX = actor.cellX;
            int nextY = actor.cellY;
            
            switch (actor.dir) {
                case Dir::Left:  nextX--; break;
                case Dir::Right: nextX++; break;
                case Dir::Up:    nextY--; break;
                case Dir::Down:  nextY++; break;
                case Dir::None:  break;
            }
            
            if (!canMoveTo(nextX, nextY)) {
                // Stop movement
                isMoving = false;
                actor.dir = Dir::None;
            }
        }
    } else {
        // Update sub-position for smooth movement
        Config& cfg = Config::instance();
        float tileSize = cfg.tileSize;
        
        glm::vec2 direction(0, 0);
        switch (actor.dir) {
            case Dir::Left:  direction = glm::vec2(-tileSize, 0); break;
            case Dir::Right: direction = glm::vec2(tileSize, 0); break;
            case Dir::Up:    direction = glm::vec2(0, -tileSize); break;
            case Dir::Down:  direction = glm::vec2(0, tileSize); break;
            case Dir::None:  break;
        }
        
        actor.subPos = direction * moveProgress;
    }
}

glm::vec2 Player::cellToWorldPos(int cellX, int cellY) const {
    Config& cfg = Config::instance();
    float tileSize = cfg.tileSize;
    return glm::vec2(cellX * tileSize + tileSize * 0.5f, 
                     cellY * tileSize + tileSize * 0.5f);
}

glm::vec2 Player::getInterpolatedPosition(float alpha) const {
    glm::vec2 currentPos = cellToWorldPos(actor.cellX, actor.cellY) + actor.subPos;
    return glm::mix(previousPos, currentPos, alpha);
}

void Player::render(SpriteBatch& batch, float alpha) {
    glm::vec2 renderPos = getInterpolatedPosition(alpha);
    
    Config& cfg = Config::instance();
    float size = cfg.tileSize * 0.8f;
    
    batch.drawQuad(renderPos.x - size/2, renderPos.y - size/2, size, size, 
                   {1.0f, 0.9f, 0.3f, 1.0f});
}

void Player::debugUI() {
    ImGui::Text("Player score: %d lives: %d", score, lives);
    ImGui::Text("Grid pos: (%d, %d)", actor.cellX, actor.cellY);
    ImGui::Text("Sub pos: (%.2f, %.2f)", actor.subPos.x, actor.subPos.y);
    ImGui::Text("Direction: %d, Next: %d", (int)actor.dir, (int)actor.nextDir);
    ImGui::Text("Moving: %s, Progress: %.2f", isMoving ? "Yes" : "No", moveProgress);
}
