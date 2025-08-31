#include "Game.h"
#include <iostream>
#include "../render/GLDevice.h"
#include "../render/SpriteBatch.h"
#include "../game/Maze.h"
#include "../game/Player.h"
#include "../core/Config.h"
#include <imgui.h>

using namespace std;
namespace game {

static SpriteBatch gSprite;

bool Game::init(){
    GLDevice::init();
    gSprite.init();
    
    // Load configuration
    Config& cfg = Config::instance();
    cfg.loadFromFile("assets/configs/game_config.json");
    
    // Initialize maze + player using config values
    Maze::instance().init(cfg.mazeW, cfg.mazeH);
    Player::instance().init();
    return true;
}

void Game::update(float dt){
    (void)dt;
    Maze::instance().update(dt);
    Player::instance().update(dt);
}

void Game::render(float alpha){
    gSprite.begin();
    Maze::instance().render(gSprite);
    Player::instance().render(gSprite, alpha);  // pass alpha for interpolation
    gSprite.flush();
}

void Game::reset(){
    // TODO: Reset all game state, re-seed RNG, etc.
    Maze::instance().init(28, 31);
    Player::instance().init();
}

void Game::renderDebugUI(){
    ImGui::Begin("EchoMaze Debug");
    Maze::instance().debugUI();
    Player::instance().debugUI();
    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    ImGui::End();
}

} // namespace game
