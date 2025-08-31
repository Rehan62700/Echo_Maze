#pragma once
#include <string>
#include <unordered_map>

struct Config {
    // Maze configuration
    int mazeW = 28;
    int mazeH = 31;
    float tileSize = 24.0f;
    
    // Reconfiguration settings
    float reconfigPeriodSec = 8.0f;
    int reconfigBudget = 6;
    int reconfigOversample = 3;
    
    // Player settings
    float playerSpeedCellsPerSec = 5.0f;
    
    // Ghost settings
    float ghostBaseSpeed = 4.5f;
    float ghostFrightenedSpeedFactor = 0.6f;
    
    // Visual settings
    float bloomIntensity = 1.2f;
    float glitchStrength = 0.4f;
    float dissolveTime = 0.35f;
    
    // Audio settings
    float musicVolume = 0.5f;
    float sfxVolume = 0.8f;
    
    // Controls (key names to GLFW key codes)
    std::unordered_map<std::string, int> controls;
    
    static Config& instance();
    bool loadFromFile(const std::string& path);
    void reload();  // reload from last loaded file
    void setDefaults();
    
private:
    Config() { setDefaults(); }
    std::string lastLoadedFile;
    
    // Helper to parse key name to GLFW key code
    int parseKeyName(const std::string& keyName) const;
};
