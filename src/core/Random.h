#pragma once
#include <random>
#include <vector>
#include <cstdint>

namespace core {

class Random {
public:
    Random();
    explicit Random(uint32_t seed);
    
    // Seed management
    void setSeed(uint32_t seed);
    uint32_t getSeed() const;
    
    // Random number generation
    float randFloat();                    // 0.0 to 1.0
    float randFloat(float min, float max);
    int randInt(int min, int max);        // inclusive range
    bool randBool(float probability = 0.5f);
    
    // Utility functions
    int randChoice(const std::vector<int>& choices);
    
    // Global instance access (for deterministic simulation)
    static Random& instance();
    static void seedGlobal(uint32_t seed);
    static float globalRandFloat();
    static float globalRandFloat(float min, float max);
    static int globalRandInt(int min, int max);
    static bool globalRandBool(float probability = 0.5f);
    
private:
    std::mt19937 rng;                     // Mersenne Twister for deterministic behavior
    std::uniform_real_distribution<float> floatDist{0.0f, 1.0f};
    uint32_t currentSeed = 0;
};

} // namespace core
