#include "Config.h"
#include <GLFW/glfw3.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

Config& Config::instance(){
    static Config cfg;
    return cfg;
}

void Config::setDefaults() {
    mazeW = 28;
    mazeH = 31;
    tileSize = 24.0f;
    
    reconfigPeriodSec = 8.0f;
    reconfigBudget = 6;
    reconfigOversample = 3;
    
    playerSpeedCellsPerSec = 5.0f;
    
    ghostBaseSpeed = 4.5f;
    ghostFrightenedSpeedFactor = 0.6f;
    
    bloomIntensity = 1.2f;
    glitchStrength = 0.4f;
    dissolveTime = 0.35f;
    
    musicVolume = 0.5f;
    sfxVolume = 0.8f;
    
    // Default controls
    controls["left"] = GLFW_KEY_A;
    controls["right"] = GLFW_KEY_D;
    controls["up"] = GLFW_KEY_W;
    controls["down"] = GLFW_KEY_S;
    controls["pause"] = GLFW_KEY_ESCAPE;
}

int Config::parseKeyName(const std::string& keyName) const {
    // Convert common key names to GLFW key codes
    std::string lower = keyName;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    if (lower == "a") return GLFW_KEY_A;
    if (lower == "b") return GLFW_KEY_B;
    if (lower == "c") return GLFW_KEY_C;
    if (lower == "d") return GLFW_KEY_D;
    if (lower == "e") return GLFW_KEY_E;
    if (lower == "f") return GLFW_KEY_F;
    if (lower == "g") return GLFW_KEY_G;
    if (lower == "h") return GLFW_KEY_H;
    if (lower == "i") return GLFW_KEY_I;
    if (lower == "j") return GLFW_KEY_J;
    if (lower == "k") return GLFW_KEY_K;
    if (lower == "l") return GLFW_KEY_L;
    if (lower == "m") return GLFW_KEY_M;
    if (lower == "n") return GLFW_KEY_N;
    if (lower == "o") return GLFW_KEY_O;
    if (lower == "p") return GLFW_KEY_P;
    if (lower == "q") return GLFW_KEY_Q;
    if (lower == "r") return GLFW_KEY_R;
    if (lower == "s") return GLFW_KEY_S;
    if (lower == "t") return GLFW_KEY_T;
    if (lower == "u") return GLFW_KEY_U;
    if (lower == "v") return GLFW_KEY_V;
    if (lower == "w") return GLFW_KEY_W;
    if (lower == "x") return GLFW_KEY_X;
    if (lower == "y") return GLFW_KEY_Y;
    if (lower == "z") return GLFW_KEY_Z;
    if (lower == "space") return GLFW_KEY_SPACE;
    if (lower == "escape") return GLFW_KEY_ESCAPE;
    if (lower == "enter") return GLFW_KEY_ENTER;
    if (lower == "tab") return GLFW_KEY_TAB;
    if (lower == "left") return GLFW_KEY_LEFT;
    if (lower == "right") return GLFW_KEY_RIGHT;
    if (lower == "up") return GLFW_KEY_UP;
    if (lower == "down") return GLFW_KEY_DOWN;
    
    return GLFW_KEY_UNKNOWN;
}

// Simple JSON-like parser for our specific config format
bool Config::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Config: Failed to open " << path << std::endl;
        return false;
    }
    
    lastLoadedFile = path;
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    
    // Very simple JSON parser - just enough for our config
    // Look for specific patterns in the JSON
    
    auto findFloat = [&content](const std::string& key) -> float {
        std::string search = "\"" + key + "\":";
        size_t pos = content.find(search);
        if (pos != std::string::npos) {
            pos += search.length();
            while (pos < content.length() && std::isspace(content[pos])) pos++;
            
            size_t end = pos;
            while (end < content.length() && (std::isdigit(content[end]) || content[end] == '.')) end++;
            
            if (end > pos) {
                return std::stof(content.substr(pos, end - pos));
            }
        }
        return 0.0f;
    };
    
    auto findInt = [&content](const std::string& key) -> int {
        std::string search = "\"" + key + "\":";
        size_t pos = content.find(search);
        if (pos != std::string::npos) {
            pos += search.length();
            while (pos < content.length() && std::isspace(content[pos])) pos++;
            
            size_t end = pos;
            while (end < content.length() && std::isdigit(content[end])) end++;
            
            if (end > pos) {
                return std::stoi(content.substr(pos, end - pos));
            }
        }
        return 0;
    };
    
    auto findString = [&content](const std::string& key) -> std::string {
        std::string search = "\"" + key + "\":\"";
        size_t pos = content.find(search);
        if (pos != std::string::npos) {
            pos += search.length();
            size_t end = content.find('"', pos);
            if (end != std::string::npos) {
                return content.substr(pos, end - pos);
            }
        }
        return "";
    };
    
    // Parse main values
    if (auto val = findFloat("tile_size"); val > 0) tileSize = val;
    
    // Parse maze section
    if (auto val = findInt("width"); val > 0) mazeW = val;
    if (auto val = findInt("height"); val > 0) mazeH = val;
    if (auto val = findFloat("period_sec"); val > 0) reconfigPeriodSec = val;
    if (auto val = findInt("budget"); val > 0) reconfigBudget = val;
    if (auto val = findInt("oversample"); val > 0) reconfigOversample = val;
    
    // Parse player section
    if (auto val = findFloat("speed_cells_per_sec"); val > 0) playerSpeedCellsPerSec = val;
    
    // Parse ghosts section
    if (auto val = findFloat("base_speed"); val > 0) ghostBaseSpeed = val;
    if (auto val = findFloat("frightened_speed_factor"); val > 0) ghostFrightenedSpeedFactor = val;
    
    // Parse visuals section
    if (auto val = findFloat("bloom_intensity"); val > 0) bloomIntensity = val;
    if (auto val = findFloat("glitch_strength"); val > 0) glitchStrength = val;
    if (auto val = findFloat("dissolve_time"); val > 0) dissolveTime = val;
    
    // Parse audio section
    if (auto val = findFloat("music_volume"); val > 0) musicVolume = val;
    if (auto val = findFloat("sfx_volume"); val > 0) sfxVolume = val;
    
    // Parse controls section
    for (const auto& controlName : {"left", "right", "up", "down", "pause"}) {
        if (auto keyName = findString(controlName); !keyName.empty()) {
            int keyCode = parseKeyName(keyName);
            if (keyCode != GLFW_KEY_UNKNOWN) {
                controls[controlName] = keyCode;
            }
        }
    }
    
    std::cout << "Config: Loaded from " << path << std::endl;
    return true;
}

void Config::reload() {
    if (!lastLoadedFile.empty()) {
        loadFromFile(lastLoadedFile);
    }
}
