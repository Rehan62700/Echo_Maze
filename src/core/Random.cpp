#include "Random.h"
#include <chrono>
#include <iostream>

namespace core {

Random::Random() {
    // Initialize with current time as default seed
    auto now = std::chrono::high_resolution_clock::now();
    auto duration = now.time_since_epoch();
    auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
    setSeed(static_cast<uint32_t>(millis));
}

Random::Random(uint32_t seed) {
    setSeed(seed);
}

void Random::setSeed(uint32_t seed) {
    currentSeed = seed;
    rng.seed(seed);
    std::cout << "Random: Seeded with " << seed << std::endl;
}

uint32_t Random::getSeed() const {
    return currentSeed;
}

float Random::randFloat() {
    return floatDist(rng);
}

float Random::randFloat(float min, float max) {
    return min + randFloat() * (max - min);
}

int Random::randInt(int min, int max) {
    if (min >= max) return min;
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

bool Random::randBool(float probability) {
    return randFloat() < probability;
}

int Random::randChoice(const std::vector<int>& choices) {
    if (choices.empty()) return 0;
    int idx = randInt(0, static_cast<int>(choices.size()) - 1);
    return choices[idx];
}

// Global random instance
static Random g_random;

Random& Random::instance() {
    return g_random;
}

void Random::seedGlobal(uint32_t seed) {
    g_random.setSeed(seed);
}

float Random::globalRandFloat() {
    return g_random.randFloat();
}

float Random::globalRandFloat(float min, float max) {
    return g_random.randFloat(min, max);
}

int Random::globalRandInt(int min, int max) {
    return g_random.randInt(min, max);
}

bool Random::globalRandBool(float probability) {
    return g_random.randBool(probability);
}

} // namespace core
