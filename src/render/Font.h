#pragma once
#include <string>
class Font {
public:
    bool load(const std::string& path, int size);
    // minimal stub - real font rendering with SDF or stb_truetype is recommended
};
