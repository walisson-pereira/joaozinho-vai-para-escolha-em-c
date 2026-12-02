#include "collision.h"

bool CheckLineIntersection(Vector2 p1, Vector2 p2, Vector2 p3, Vector2 p4) {
    float denom = (p4.y - p3.y) * (p2.x - p1.x) - (p4.x - p3.x) * (p2.y - p1.y);
    if (denom == 0.0f) return false;

    float ua = ((p4.x - p3.x) * (p1.y - p3.y) - (p4.y - p3.y) * (p1.x - p3.x)) / denom;
    float ub = ((p2.x - p1.x) * (p1.y - p3.y) - (p2.y - p1.y) * (p1.x - p3.x)) / denom;

    return (ua >= 0.0f && ua <= 1.0f && ub >= 0.0f && ub <= 1.0f);
}

bool CheckPointInPoly(Vector2 pt, const Vector2 *poly, int count) {
    if (count < 3) return false;
    bool inside = false;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        if (((poly[i].y > pt.y) != (poly[j].y > pt.y)) &&
            (pt.x < (poly[j].x - poly[i].x) * (pt.y - poly[i].y) / (poly[j].y - poly[i].y) + poly[i].x)) {
            inside = !inside;
        }
    }
    return inside;
}

bool CheckCollisionPolyPoly(const Vector2 *polyA, int countA, const Vector2 *polyB, int countB) {
    if (countA < 3 || countB < 3) return false;

    // Check edge intersections
    for (int i = 0; i < countA; i++) {
        int nextA = (i + 1 == countA) ? 0 : i + 1;
        for (int j = 0; j < countB; j++) {
            int nextB = (j + 1 == countB) ? 0 : j + 1;
            if (CheckLineIntersection(polyA[i], polyA[nextA], polyB[j], polyB[nextB])) {
                return true;
            }
        }
    }

    // Check interior inclusion
    if (CheckPointInPoly(polyB[0], polyA, countA)) return true;
    if (CheckPointInPoly(polyA[0], polyB, countB)) return true;

    return false;
}
