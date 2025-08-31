#pragma once
#include <cmath>

namespace glm {

struct vec2 {
    float x, y;
    
    vec2() : x(0.0f), y(0.0f) {}
    vec2(float x_, float y_) : x(x_), y(y_) {}
    vec2(float s) : x(s), y(s) {}
    
    vec2 operator+(const vec2& other) const {
        return vec2(x + other.x, y + other.y);
    }
    
    vec2 operator-(const vec2& other) const {
        return vec2(x - other.x, y - other.y);
    }
    
    vec2 operator*(float s) const {
        return vec2(x * s, y * s);
    }
    
    vec2& operator+=(const vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    
    vec2& operator*=(float s) {
        x *= s;
        y *= s;
        return *this;
    }
};

struct vec4 {
    union {
        struct { float x, y, z, w; };
        struct { float r, g, b, a; };
    };
    
    vec4() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
    vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    vec4(float s) : x(s), y(s), z(s), w(s) {}
    
    vec4 operator*(float s) const {
        return vec4(x * s, y * s, z * s, w * s);
    }
};

// Linear interpolation
inline vec2 mix(const vec2& a, const vec2& b, float t) {
    return vec2(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y));
}

inline vec4 mix(const vec4& a, const vec4& b, float t) {
    return vec4(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y), 
                a.z + t * (b.z - a.z), a.w + t * (b.w - a.w));
}

} // namespace glm