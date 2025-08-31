#include "Maze.h"
#include "../core/Config.h"
#include <imgui.h>
#include <iostream>
#include <algorithm>

Maze& Maze::instance() { 
    static Maze m; 
    return m; 
}

void Maze::init(int w, int h) {
    W = w; 
    H = h;
    cells.assign(W * H, CellState{});
    
    // Initialize all to empty
    for (auto& cell : cells) {
        cell.type = Cell::Empty;
        cell.dissolving = false;
        cell.dissolveT = 0.0f;
    }
    
    // Simple border walls
    for (int x = 0; x < W; ++x) { 
        set(x, 0, Cell::Wall); 
        set(x, H - 1, Cell::Wall); 
    }
    for (int y = 0; y < H; ++y) { 
        set(0, y, Cell::Wall); 
        set(W - 1, y, Cell::Wall); 
    }
    
    // Fill checkerboard walls as a demo
    for (int y = 2; y < H - 2; y += 2) {
        for (int x = 2; x < W - 2; x += 2) {
            set(x, y, Cell::Wall);
        }
    }
    
    // Place orbs
    for (int y = 1; y < H - 1; y++) {
        for (int x = 1; x < W - 1; x++) {
            if (at(x, y) == Cell::Empty && (x + y) % 7 == 0) {
                set(x, y, Cell::Orb);
            }
        }
    }
    
    // Spawn point
    set(1, 1, Cell::Spawn);
    
    // Initialize reconfiguration timer
    Config& cfg = Config::instance();
    reconfigTimer = cfg.reconfigPeriodSec;
    
    // Build navigation graph
    rebuildNavGraph();
}

void Maze::update(float dt) {
    Config& cfg = Config::instance();
    
    // Update dissolution animations
    updateDissolutionAnimations(dt);
    
    // Update reconfiguration timer
    reconfigTimer -= dt;
    if (reconfigTimer <= 0.0f) {
        reconfigure();
        reconfigTimer = cfg.reconfigPeriodSec;
    }
}

void Maze::updateDissolutionAnimations(float dt) {
    Config& cfg = Config::instance();
    float dissolveSpeed = 1.0f / cfg.dissolveTime;
    
    bool anyDissolving = false;
    for (auto& cellState : cells) {
        if (cellState.dissolving) {
            cellState.dissolveT += dissolveSpeed * dt;
            if (cellState.dissolveT >= 1.0f) {
                cellState.dissolveT = 1.0f;
                cellState.dissolving = false;
                // Animation complete - cell has fully changed
            }
            anyDissolving = true;
        }
    }
    
    // If any cells finished dissolving, rebuild nav graph
    if (anyDissolving) {
        // We could be more efficient and only rebuild when dissolution completes
        rebuildNavGraph();
    }
}

void Maze::rebuildNavGraph() {
    // Create passability mask for NavGraph
    std::vector<unsigned char> passable(W * H);
    
    for (int i = 0; i < W * H; ++i) {
        Cell cellType = cells[i].type;
        // Consider passable: Empty, Orb, PowerOrb, Spawn
        passable[i] = (cellType == Cell::Empty || 
                      cellType == Cell::Orb || 
                      cellType == Cell::PowerOrb || 
                      cellType == Cell::Spawn) ? 1 : 0;
    }
    
    navGraph.rebuild(W, H, passable.data());
}

void Maze::render(SpriteBatch& batch) {
    Config& cfg = Config::instance();
    const float cellSize = cfg.tileSize;
    
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            const CellState& cellState = cells[y * W + x];
            Cell c = cellState.type;
            
            glm::vec4 color(0.05f, 0.05f, 0.06f, 1.0f);  // Default empty
            
            if (c == Cell::Wall) color = glm::vec4(0.05f, 0.7f, 1.0f, 1.0f);
            else if (c == Cell::Orb) color = glm::vec4(1.0f, 0.7f, 0.2f, 1.0f);
            else if (c == Cell::PowerOrb) color = glm::vec4(0.9f, 0.3f, 1.0f, 1.0f);
            else if (c == Cell::Spawn) color = glm::vec4(0.2f, 0.9f, 0.3f, 1.0f);
            else if (c == Cell::ReservedDoor) color = glm::vec4(0.8f, 0.8f, 0.1f, 1.0f);
            
            // Apply dissolution effect
            if (cellState.dissolving) {
                // Fade or modify color based on dissolveT
                float alpha = 1.0f - cellState.dissolveT;
                color.a *= alpha;
            }
            
            batch.drawQuad(x * cellSize, y * cellSize, cellSize - 1, cellSize - 1, color);
        }
    }
}

void Maze::debugUI() {
    ImGui::Text("Maze %d x %d", W, H);
    ImGui::Text("Reconfig timer: %.2f", reconfigTimer);
    
    if (ImGui::Button("Trigger Reconfigure")) {
        reconfigure();
    }
    
    if (ImGui::Button("Rebuild NavGraph")) {
        rebuildNavGraph();
    }
    
    // Count cell types
    int wallCount = 0, orbCount = 0, emptyCount = 0;
    for (const auto& cellState : cells) {
        switch (cellState.type) {
            case Cell::Wall: wallCount++; break;
            case Cell::Orb: orbCount++; break;
            case Cell::Empty: emptyCount++; break;
            default: break;
        }
    }
    
    ImGui::Text("Walls: %d, Orbs: %d, Empty: %d", wallCount, orbCount, emptyCount);
}

Cell Maze::at(int x, int y) const {
    if (x < 0 || x >= W || y < 0 || y >= H) return Cell::Wall;
    return cells[y * W + x].type;
}

void Maze::set(int x, int y, Cell c) {
    if (x < 0 || x >= W || y < 0 || y >= H) return;
    cells[y * W + x].type = c;
    cells[y * W + x].dissolving = false;
    cells[y * W + x].dissolveT = 0.0f;
}

bool Maze::isPassable(int x, int y) const {
    Cell c = at(x, y);
    return c == Cell::Empty || c == Cell::Orb || c == Cell::PowerOrb || c == Cell::Spawn;
}

std::vector<int> Maze::getNeighborCells(int idx) const {
    if (idx < 0 || idx >= W * H) return {};
    
    int x, y;
    indexToCoords(idx, x, y);
    
    std::vector<int> neighbors;
    
    // Check 4-connected neighbors
    for (int dx = -1; dx <= 1; dx += 2) {
        int nx = x + dx;
        if (nx >= 0 && nx < W && isPassable(nx, y)) {
            neighbors.push_back(coordsToIndex(nx, y));
        }
    }
    
    for (int dy = -1; dy <= 1; dy += 2) {
        int ny = y + dy;
        if (ny >= 0 && ny < H && isPassable(x, ny)) {
            neighbors.push_back(coordsToIndex(x, ny));
        }
    }
    
    return neighbors;
}

void Maze::scheduleDissolveAnimation(int x, int y) {
    if (x < 0 || x >= W || y < 0 || y >= H) return;
    
    CellState& cellState = cells[y * W + x];
    cellState.dissolving = true;
    cellState.dissolveT = 0.0f;
}

void Maze::reconfigure() {
    // TODO: Implement safe maze reconfiguration algorithm from design document section 7B
    // For now, just a placeholder that randomly flips a few cells
    
    std::cout << "Maze reconfiguration triggered (placeholder implementation)" << std::endl;
    
    // Simple placeholder: flip a random wall to empty or vice versa
    Config& cfg = Config::instance();
    int budget = cfg.reconfigBudget;
    
    for (int attempt = 0; attempt < budget; ++attempt) {
        int x = 2 + (rand() % (W - 4));
        int y = 2 + (rand() % (H - 4));
        
        if (at(x, y) == Cell::Wall) {
            set(x, y, Cell::Empty);
            scheduleDissolveAnimation(x, y);
        } else if (at(x, y) == Cell::Empty) {
            set(x, y, Cell::Wall);
            scheduleDissolveAnimation(x, y);
        }
    }
    
    // Rebuild nav graph after changes
    rebuildNavGraph();
}
