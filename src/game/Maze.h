#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "../render/SpriteBatch.h"
#include "NavGraph.h"

// Updated Cell enum to match design document section 5
enum class Cell : uint8_t { 
    Empty = 0, Wall = 1, Orb = 2, PowerOrb = 3, Spawn = 4, ReservedDoor = 5 
};

// Cell state for dissolution animation as specified in design document
struct CellState {
    Cell type = Cell::Empty;
    bool dissolving = false;
    float dissolveT = 0.0f;  // 0.0 to 1.0
};

class Maze {
public:
    static Maze& instance();
    void init(int w, int h);
    void update(float dt);
    void render(SpriteBatch& batch);
    void debugUI();
    
    // Basic accessors
    int width() const { return W; }
    int height() const { return H; }
    Cell at(int x, int y) const;
    void set(int x, int y, Cell c);
    
    // Pathfinding and navigation support
    bool isPassable(int x, int y) const;
    std::vector<int> getNeighborCells(int idx) const;
    NavGraph& getNavGraph() { return navGraph; }
    
    // Reconfiguration (future implementation)
    void reconfigure();  // the central mechanic
    void scheduleDissolveAnimation(int x, int y);
    
    // Utility functions
    int coordsToIndex(int x, int y) const { return y * W + x; }
    void indexToCoords(int idx, int& x, int& y) const { x = idx % W; y = idx / W; }
    
private:
    Maze() = default;
    int W = 0, H = 0;
    std::vector<CellState> cells;  // Changed from vector<Cell> to support dissolution
    NavGraph navGraph;
    
    // Reconfiguration state
    float reconfigTimer = 0.0f;
    
    void rebuildNavGraph();
    void updateDissolutionAnimations(float dt);
};
