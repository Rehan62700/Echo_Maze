#pragma once
#include <vector>

class NavGraph {
public:
    void rebuild(int W, int H, const unsigned char* passable); // passable = bitmask per cell
    void distanceFrom(int sx, int sy, std::vector<int>& outDist);
    
    // Additional helper methods
    int nextStepTo(int fromIdx, int targetIdx, const std::vector<int>& distanceField);
    bool isPassable(int x, int y) const;
    std::vector<int> getNeighbors(int cellIdx) const;
    
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
private:
    int width = 0;
    int height = 0;
    std::vector<bool> passabilityMask;
    std::vector<std::vector<int>> adjacency;  // adjacency[cellIdx] = list of neighbor indices
};
