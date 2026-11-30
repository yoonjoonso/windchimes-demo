// Source: https://wickedengine.net/category/devblog/2020/04/26/capsule-collision-detection/index.html
#include "collision.hpp"

using namespace glm;

vec3 closestPointOnLineSegment(vec3 a, vec3 b, vec3 point)
{
    vec3 ab = b - a;
    float t = dot(point - a, ab) / dot(ab, ab);
    return a + clamp(t, 0.0f, 1.0f) * ab;
}

bool intersects(const Collidable& a, const Collidable& b, vec3& normal, float& depth)
{
    vec3 a_Normal = normalize(a.getTop() - a.getBottom());
    vec3 a_LineEndOffset = a_Normal * a.getRadius();
    vec3 a_A = a.getBottom() + a_LineEndOffset;
    vec3 a_B = a.getTop() - a_LineEndOffset;

    vec3 b_Normal = normalize(b.getTop() - b.getBottom());
    vec3 b_LineEndOffset = b_Normal * b.getRadius();
    vec3 b_A = b.getBottom() + b_LineEndOffset;
    vec3 b_B = b.getTop() - b_LineEndOffset;

    vec3 bestA = a_A;
    vec3 bestB = closestPointOnLineSegment(b_A, b_B, a_A);

    // Sample 10 segments along the line
    for (int i = 1; i <= 10; i++)
    {
        vec3 pointA = mix(a_A, a_B, i / 10.0f);
        vec3 pointB = closestPointOnLineSegment(b_A, b_B, pointA);
        if (length(pointA - pointB) < length(bestA - bestB))
        {
            bestA = pointA;
            bestB = pointB;
        }
    }

    vec3 penetration = bestA - bestB;
    float len = length(penetration);
    normal = penetration / len;
    depth = a.getRadius() + b.getRadius() - len;
    return depth > 0;
}