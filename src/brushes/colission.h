#pragma once
#include <cmath>

// ---------- Basic types ----------

// A simple 3D vector (a point or a direction).
struct Vec3 {
    float x = 0, y = 0, z = 0;
    Vec3 operator+(Vec3 o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(Vec3 o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    float length() const { return std::sqrt(x * x + y * y + z * z); }
};

// A box that does not rotate. It is defined by its two opposite corners.
struct Box3 {
    Vec3 min;  // corner with the smallest x, y, z
    Vec3 max;  // corner with the biggest x, y, z
};

// A sphere: a center point and a radius.
struct Sphere {
    Vec3  center;
    float radius = 0;
};

// ---------- Result of a collision test ----------

struct Hit3 {
    bool  hit   = false;  // true if the two shapes overlap
    Vec3  normal;         // direction that points from shape A to shape B
    float depth = 0;      // how deep they overlap

    // To separate the shapes: move B by (normal * depth),
    // or move A by (-normal * depth).
};

// ---------- Collision tests ----------
// In every function: A is the first argument, B is the second.

Hit3 collide(const Box3&    a, const Box3&    b);  // box vs box
Hit3 collide(const Sphere&  a, const Sphere&  b);  // sphere vs sphere
Hit3 collide(const Sphere&  a, const Box3&    b);  // sphere vs box