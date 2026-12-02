#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"
#include <stdbool.h>

#define MAX_POLY_POINTS 8

typedef struct {
    Vector2 points[MAX_POLY_POINTS];
    int count;
} Polygon;

// Check line-line intersection
bool CheckLineIntersection(Vector2 p1, Vector2 p2, Vector2 p3, Vector2 p4);

// Check if point is inside polygon (ray casting)
bool CheckPointInPoly(Vector2 pt, const Vector2 *poly, int count);

// Check if two polygons collide (edges intersect or one contains a point of the other)
bool CheckCollisionPolyPoly(const Vector2 *polyA, int countA, const Vector2 *polyB, int countB);

#endif // COLLISION_H
