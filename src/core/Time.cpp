#include "Time.h"

using namespace std::chrono;
namespace core {

Time::Time() : last(steady_clock::now()), startTime(steady_clock::now()) {}

double Time::tick() {
    if (paused) {
        return 0.0; // No time passes while paused
    }
    
    auto now = steady_clock::now();
    duration<double> dt = now - last;
    last = now;
    
    tickCount++;
    
    // Apply time scaling
    return dt.count() * timeScale;
}

double Time::getSeconds() const {
    auto now = steady_clock::now();
    duration<double> elapsed = now - startTime;
    return elapsed.count() - pausedTime;
}

uint64_t Time::getTicks() const {
    return tickCount;
}

void Time::pause() {
    if (!paused) {
        paused = true;
        // Record when we paused for accurate getSeconds()
        auto now = steady_clock::now();
        last = now;
    }
}

void Time::unpause() {
    if (paused) {
        paused = false;
        // Update pausedTime accumulator
        auto now = steady_clock::now();
        duration<double> pauseDuration = now - last;
        pausedTime += pauseDuration.count();
        last = now;
    }
}

} // namespace core
