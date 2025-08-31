#include "Input.h"
#include "../core/Config.h"
#include <cstring>
#include <iostream>

Input& Input::instance() {
    static Input input;
    return input;
}

void Input::init(GLFWwindow* win) {
    window = win;
    
    // Initialize key states
    memset(currentKeys, false, sizeof(currentKeys));
    memset(previousKeys, false, sizeof(previousKeys));
    
    // Set default mappings (will be overridden by config)
    actionToKey[GameAction::MoveLeft] = GLFW_KEY_A;
    actionToKey[GameAction::MoveRight] = GLFW_KEY_D;
    actionToKey[GameAction::MoveUp] = GLFW_KEY_W;
    actionToKey[GameAction::MoveDown] = GLFW_KEY_S;
    actionToKey[GameAction::Pause] = GLFW_KEY_ESCAPE;
    
    loadMappingsFromConfig();
}

void Input::update() {
    if (!window) return;
    
    // Copy current to previous
    memcpy(previousKeys, currentKeys, sizeof(currentKeys));
    
    // Update current state
    updateKeyStates();
}

void Input::updateKeyStates() {
    for (int key = 0; key <= GLFW_KEY_LAST; ++key) {
        currentKeys[key] = glfwGetKey(window, key) == GLFW_PRESS;
    }
}

bool Input::isKeyDown(int key) const {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return currentKeys[key];
}

bool Input::isKeyPressed(int key) const {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return currentKeys[key] && !previousKeys[key];
}

bool Input::isKeyReleased(int key) const {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return !currentKeys[key] && previousKeys[key];
}

bool Input::isActionDown(GameAction action) const {
    int key = getKeyForAction(action);
    return key != -1 ? isKeyDown(key) : false;
}

bool Input::isActionPressed(GameAction action) const {
    int key = getKeyForAction(action);
    return key != -1 ? isKeyPressed(key) : false;
}

bool Input::isActionReleased(GameAction action) const {
    int key = getKeyForAction(action);
    return key != -1 ? isKeyReleased(key) : false;
}

void Input::mapAction(GameAction action, int key) {
    actionToKey[action] = key;
}

int Input::getKeyForAction(GameAction action) const {
    auto it = actionToKey.find(action);
    return it != actionToKey.end() ? it->second : -1;
}

void Input::loadMappingsFromConfig() {
    Config& cfg = Config::instance();
    
    // Load key mappings from config
    auto it = cfg.controls.find("left");
    if (it != cfg.controls.end()) actionToKey[GameAction::MoveLeft] = it->second;
    
    it = cfg.controls.find("right");
    if (it != cfg.controls.end()) actionToKey[GameAction::MoveRight] = it->second;
    
    it = cfg.controls.find("up");
    if (it != cfg.controls.end()) actionToKey[GameAction::MoveUp] = it->second;
    
    it = cfg.controls.find("down");
    if (it != cfg.controls.end()) actionToKey[GameAction::MoveDown] = it->second;
    
    it = cfg.controls.find("pause");
    if (it != cfg.controls.end()) actionToKey[GameAction::Pause] = it->second;
}

Input::GamepadState Input::getGamepadState(int joystickId) {
    GamepadState state;
    
    if (glfwJoystickPresent(joystickId)) {
        state.connected = true;
        
        int axisCount;
        const float* axes = glfwGetJoystickAxes(joystickId, &axisCount);
        if (axes && axisCount > 0) {
            int copyCount = axisCount < 6 ? axisCount : 6;
            memcpy(state.axes, axes, copyCount * sizeof(float));
        }
        
        int buttonCount;
        const unsigned char* buttons = glfwGetJoystickButtons(joystickId, &buttonCount);
        if (buttons && buttonCount > 0) {
            int copyCount = buttonCount < 15 ? buttonCount : 15;
            for (int i = 0; i < copyCount; ++i) {
                state.buttons[i] = buttons[i] == GLFW_PRESS;
            }
        }
    }
    
    return state;
}
