#pragma once
#include <chrono>

namespace core {
struct Time {
    Time();
    double tick(); // returns dt in seconds
    
    // Additional utilities for debugging and control
    double getSeconds() const;     // total elapsed time since creation
    uint64_t getTicks() const;     // total number of ticks (calls to tick())
    
    // Pause/unpause functionality for debugging
    void pause();
    void unpause();
    bool isPaused() const { return paused; }
    
    // Time scaling (for debugging - fast forward, slow motion)
    void setTimeScale(double scale) { timeScale = scale; }
    double getTimeScale() const { return timeScale; }
    
private:
    std::chrono::steady_clock::time_point last;
    std::chrono::steady_clock::time_point startTime;
    uint64_t tickCount = 0;
    bool paused = false;
    double timeScale = 1.0;
    double pausedTime = 0.0;  // accumulated time while paused
};
}
