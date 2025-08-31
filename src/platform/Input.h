#pragma once
#include <GLFW/glfw3.h>
#include <unordered_map>
#include <string>

enum class GameAction {
    MoveLeft, MoveRight, MoveUp, MoveDown,
    Pause, None
};

class Input {
public:
    static Input& instance();
    
    void init(GLFWwindow* window);
    void update();  // call each frame to update key states
    
    // Key state queries
    bool isKeyDown(int key) const;
    bool isKeyPressed(int key) const;   // true only on first frame
    bool isKeyReleased(int key) const;  // true only on first frame
    
    // Game action queries
    bool isActionDown(GameAction action) const;
    bool isActionPressed(GameAction action) const;
    bool isActionReleased(GameAction action) const;
    
    // Configuration
    void mapAction(GameAction action, int key);
    void loadMappingsFromConfig();  // read from Config singleton
    
    // Gamepad support
    struct GamepadState {
        bool connected = false;
        float axes[6] = {0};
        bool buttons[15] = {false};
    };
    GamepadState getGamepadState(int joystickId = 0);
    
private:
    Input() = default;
    GLFWwindow* window = nullptr;
    
    // Key state tracking
    bool currentKeys[GLFW_KEY_LAST + 1] = {false};
    bool previousKeys[GLFW_KEY_LAST + 1] = {false};
    
    // Action mappings
    std::unordered_map<GameAction, int> actionToKey;
    
    void updateKeyStates();
    int getKeyForAction(GameAction action) const;
};
