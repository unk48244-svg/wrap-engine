#pragma once

#include <cmath>
#include <algorithm>
#include <limits>

namespace col {

// Vec3
struct Vec3 {
    float x = 0, y = 0, z = 0;

    Vec3() = default;
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(float s)       const { return {x * s, y * s, z * s}; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
};

// Cube
// Куб/коробка, выровненная по осям. Хранится центр и половинные размеры.
struct Cube {
    Vec3 center;
    Vec3 half{0.5f, 0.5f, 0.5f};

    Cube() = default;
    // Коробка с центром c и половинными размерами h
    Cube(const Vec3& c, const Vec3& h) : center(c), half(h) {}
    // Настоящий куб: центр c и длина ребра size
    Cube(const Vec3& c, float size) : center(c), half(size * 0.5f, size * 0.5f, size * 0.5f) {}

    Vec3 min() const { return center - half; }
    Vec3 max() const { return center + half; }
};

// Пересечение
// Просто проверка: пересекаются ли два куба.
inline bool Intersects(const Cube& a, const Cube& b) {
    return std::fabs(a.center.x - b.center.x) <= a.half.x + b.half.x &&
           std::fabs(a.center.y - b.center.y) <= a.half.y + b.half.y &&
           std::fabs(a.center.z - b.center.z) <= a.half.z + b.half.z;
}

// Лежит ли точка внутри куба.
inline bool Contains(const Cube& c, const Vec3& p) {
    return std::fabs(p.x - c.center.x) <= c.half.x &&
           std::fabs(p.y - c.center.y) <= c.half.y &&
           std::fabs(p.z - c.center.z) <= c.half.z;
}

// Подробная коллизия
struct Hit {
    bool  hit   = false;
    Vec3  normal;        // куда нужно двигать куб A, чтобы выйти из B (ось, единичная)
    float depth = 0.0f;  // на сколько кубы вдавлены друг в друга
};

inline Hit GetCollision(const Cube& a, const Cube& b) {
    Hit h;
    Vec3 d = a.center - b.center;

    // глубина проникновения по каждой оси
    float ox = a.half.x + b.half.x - std::fabs(d.x);
    float oy = a.half.y + b.half.y - std::fabs(d.y);
    float oz = a.half.z + b.half.z - std::fabs(d.z);

    if (ox <= 0 || oy <= 0 || oz <= 0) return h; // нет столкновения

    h.hit = true;
    // выталкиваем по оси с наименьшим проникновением
    if (ox <= oy && ox <= oz) {
        h.depth  = ox;
        h.normal = Vec3(d.x < 0 ? -1.0f : 1.0f, 0, 0);
    } else if (oy <= oz) {
        h.depth  = oy;
        h.normal = Vec3(0, d.y < 0 ? -1.0f : 1.0f, 0);
    } else {
        h.depth  = oz;
        h.normal = Vec3(0, 0, d.z < 0 ? -1.0f : 1.0f);
    }
    return h;
}

// Выталкивает куб `moving` из куба `solid`. Возвращает true, если была коллизия.
inline bool Resolve(Cube& moving, const Cube& solid) {
    Hit h = GetCollision(moving, solid);
    if (!h.hit) return false;
    moving.center += h.normal * h.depth;
    return true;
}