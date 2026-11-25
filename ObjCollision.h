#pragma once
#include "ObjLoader.h"
#include <DirectXMath.h>
#include <algorithm>
#include <cfloat>
#include <cmath>

struct AABB { float low[3], high[3]; };

inline constexpr AABB CollisionArena = {{-3.0f, -2.0f, -1.0f}, {3.0f, 2.0f, 3.0f}};

inline bool Overlaps(const AABB& a, const AABB& b)
{
    for (int axis = 0; axis < 3; ++axis) {
        if (a.high[axis] < b.low[axis] || b.high[axis] < a.low[axis]) return false;
    }
    return true;
}

inline bool InsideCollisionArena(const AABB& box)
{
    for (int axis = 0; axis < 3; ++axis) {
        if (box.low[axis] < CollisionArena.low[axis] || box.high[axis] > CollisionArena.high[axis]) return false;
    }
    return true;
}

// Use the complete rendering transform, including the model's fit and rotation.
inline AABB WorldBounds(const ObjMesh& mesh, DirectX::FXMMATRIX world)
{
    AABB box = {{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
    for (const auto& v : mesh.vertices) {
        DirectX::XMFLOAT3 p;
        DirectX::XMStoreFloat3(&p, DirectX::XMVector3TransformCoord(
            DirectX::XMVectorSet(v.x, v.y, v.z, 1), world));
        const float values[] = {p.x, p.y, p.z};
        for (int axis = 0; axis < 3; ++axis) {
            box.low[axis] = (std::min)(box.low[axis], values[axis]);
            box.high[axis] = (std::max)(box.high[axis], values[axis]);
        }
    }
    return box;
}

struct CollisionBody {
    float position[3];
    float velocity[3];
};

inline bool ResolveCollision(const AABB& a, const AABB& b, CollisionBody& first, CollisionBody& second)
{
    float depth = FLT_MAX, direction = 1;
    int normalAxis = 0;
    for (int axis = 0; axis < 3; ++axis) {
        if (a.high[axis] < b.low[axis] || b.high[axis] < a.low[axis]) return false;
        const float negative = a.high[axis] - b.low[axis];
        const float positive = b.high[axis] - a.low[axis];
        const float overlap = (std::min)(negative, positive);
        if (overlap < depth) {
            depth = overlap; normalAxis = axis;
            direction = negative < positive ? 1.0f : -1.0f;
        }
    }
    // Separate the pair, then exchange normal velocities for equal masses.
    const float correction = (depth + 0.0001f) * 0.5f * direction;
    first.position[normalAxis] -= correction;
    second.position[normalAxis] += correction;
    if ((first.velocity[normalAxis] - second.velocity[normalAxis]) * direction > 0)
        std::swap(first.velocity[normalAxis], second.velocity[normalAxis]);
    return true;
}

inline void ResolveWalls(const AABB& box, CollisionBody& body)
{
    const auto& [low, high] = CollisionArena;
    for (int axis = 0; axis < 3; ++axis) {
        if (box.low[axis] < low[axis]) {
            body.position[axis] += low[axis] - box.low[axis];
            body.velocity[axis] = std::fabs(body.velocity[axis]);
        } else if (box.high[axis] > high[axis]) {
            body.position[axis] -= box.high[axis] - high[axis];
            body.velocity[axis] = -std::fabs(body.velocity[axis]);
        }
    }
}
