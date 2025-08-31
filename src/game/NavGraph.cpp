#include "NavGraph.h"
#include <queue>
#include <algorithm>
#include <limits>

void NavGraph::rebuild(int W, int H, const unsigned char* passable) {
    width = W;
    height = H;
    
    // Store passability mask
    passabilityMask.assign(W * H, false);
    for (int i = 0; i < W * H; ++i) {
        passabilityMask[i] = (passable[i] != 0);
    }
    
    // Build adjacency information (could be optimized further)
    adjacency.assign(W * H, std::vector<int>());
    
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            int idx = y * W + x;
            if (!passabilityMask[idx]) continue;
            
            // Check 4-connected neighbors
            for (int dir = 0; dir < 4; ++dir) {
                int nx, ny;
                switch (dir) {
                    case 0: nx = x - 1; ny = y; break;  // Left
                    case 1: nx = x + 1; ny = y; break;  // Right
                    case 2: nx = x; ny = y - 1; break;  // Up
                    case 3: nx = x; ny = y + 1; break;  // Down
                }
                
                if (nx >= 0 && nx < W && ny >= 0 && ny < H) {
                    int nidx = ny * W + nx;
                    if (passabilityMask[nidx]) {
                        adjacency[idx].push_back(nidx);
                    }
                }
            }
        }
    }
}

void NavGraph::distanceFrom(int sx, int sy, std::vector<int>& outDist) {
    if (width <= 0 || height <= 0) return;
    
    const int N = width * height;
    const int startIdx = sy * width + sx;
    
    // Initialize distance array
    outDist.assign(N, -1);
    
    // BFS implementation from design document section 7A
    std::queue<int> q;
    outDist[startIdx] = 0;
    q.push(startIdx);
    
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        
        // Check all 4 neighbors using adjacency list
        for (int neighbor : adjacency[cur]) {
            if (outDist[neighbor] == -1) {  // Not visited
                outDist[neighbor] = outDist[cur] + 1;
                q.push(neighbor);
            }
        }
    }
}

int NavGraph::nextStepTo(int fromIdx, int targetIdx, const std::vector<int>& distanceField) {
    if (fromIdx < 0 || fromIdx >= (int)adjacency.size()) return -1;
    if (targetIdx < 0 || targetIdx >= (int)distanceField.size()) return -1;
    if (distanceField[targetIdx] == -1) return -1;  // Target unreachable
    
    int bestNeighbor = -1;
    int bestDistance = std::numeric_limits<int>::max();
    
    // Find neighbor with smallest distance to target
    for (int neighbor : adjacency[fromIdx]) {
        if (neighbor < (int)distanceField.size() && 
            distanceField[neighbor] != -1 && 
            distanceField[neighbor] < bestDistance) {
            bestDistance = distanceField[neighbor];
            bestNeighbor = neighbor;
        }
    }
    
    return bestNeighbor;
}

bool NavGraph::isPassable(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return false;
    int idx = y * width + x;
    return idx < (int)passabilityMask.size() && passabilityMask[idx];
}

std::vector<int> NavGraph::getNeighbors(int cellIdx) const {
    if (cellIdx < 0 || cellIdx >= (int)adjacency.size()) {
        return std::vector<int>();
    }
    return adjacency[cellIdx];
}

