#include "Collision3D.h"
#include <algorithm>

// ---------- Box vs Box ----------
Hit3 collide(const Box3& a, const Box3& b) {
    Hit3 h;

    // How much the boxes overlap on each axis.
    float ox = std::min(a.max.x, b.max.x) - std::max(a.min.x, b.min.x);
    float oy = std::min(a.max.y, b.max.y) - std::max(a.min.y, b.min.y);
    float oz = std::min(a.max.z, b.max.z) - std::max(a.min.z, b.min.z);

    // If they do not overlap on one axis, there is no collision.
    if (ox <= 0 || oy <= 0 || oz <= 0) return h;

    h.hit = true;

    // Push out along the axis with the SMALLEST overlap (shortest way out).
    // Compare the box centers to know which side B is on.
    if (ox <= oy && ox <= oz) {
        h.depth  = ox;
        h.normal = {(a.min.x + a.max.x) < (b.min.x + b.max.x) ? 1.0f : -1.0f, 0, 0};
    } else if (oy <= oz) {
        h.depth  = oy;
        h.normal = {0, (a.min.y + a.max.y) < (b.min.y + b.max.y) ? 1.0f : -1.0f, 0};
    } else {
        h.depth  = oz;
        h.normal = {0, 0, (a.min.z + a.max.z) < (b.min.z + b.max.z) ? 1.0f : -1.0f};
    }
    return h;
}

// ---------- Sphere vs Sphere ----------
Hit3 collide(const Sphere& a, const Sphere& b) {
    Hit3 h;

    Vec3  delta = b.center - a.center;   // from A to B
    float radii = a.radius + b.radius;
    float dist  = delta.length();

    // If the centers are farther than both radii together, no collision.
    if (dist >= radii) return h;

    h.hit   = true;
    h.depth = radii - dist;
    // If both centers are at the same spot, pick any direction.
    h.normal = (dist > 0) ? delta * (1.0f / dist) : Vec3{1, 0, 0};
    return h;
}

// ---------- Sphere vs Box ----------
Hit3 collide(const Sphere& a, const Box3& b) {
    Hit3 h;
    const Vec3& c = a.center;

    // Find the point on the box that is closest to the sphere center.
    Vec3 closest = {std::clamp(c.x, b.min.x, b.max.x),
                    std::clamp(c.y, b.min.y, b.max.y),
                    std::clamp(c.z, b.min.z, b.max.z)};

    Vec3  delta = closest - c;           // from sphere to box
    float dist  = delta.length();

    // Case 1: the sphere center is OUTSIDE the box.
    if (dist > 0) {
        if (dist >= a.radius) return h;  // too far, no collision
        h.hit    = true;
        h.depth  = a.radius - dist;
        h.normal = delta * (1.0f / dist);
        return h;
    }

    // Case 2: the sphere center is INSIDE the box.
    // Find the closest box face and push the sphere out through it.
    float d[6] = {c.x - b.min.x, b.max.x - c.x,   // left, right
                  c.y - b.min.y, b.max.y - c.y,   // bottom, top
                  c.z - b.min.z, b.max.z - c.z};  // back, front
    int best = 0;
    for (int i = 1; i < 6; i++)
        if (d[i] < d[best]) best = i;

    h.hit   = true;
    h.depth = d[best] + a.radius;  // go to the face, then one full radius more

    // Normal points from sphere to box, so it is the opposite of the exit way.
    static const Vec3 dirs[6] = {{ 1, 0, 0}, {-1, 0, 0},
                                 { 0, 1, 0}, { 0,-1, 0},
                                 { 0, 0, 1}, { 0, 0,-1}};
    h.normal = dirs[best];
    return h;
}