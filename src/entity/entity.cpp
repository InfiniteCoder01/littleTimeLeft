#include "entity.h"
#include "level.h"

int Entity::collides() const {
    const int x1 = pos.x, x2 = pos.x + size.x;
    const int y1 = pos.y, y2 = pos.y + size.y;
    if (x1 < 0 || y1 < 0 | x2 >= level.width || y2 >= level.height) return 2;
    for (int y = y1; y < y2; y++) {
        for (int x = x1; x < x2; x++) {
            const auto c = GetImageColor(level, x, y);
            if ((c.r + c.g + c.b) < 128 * 3) return 1;
        }
    }
    return 0;
}

bool Entity::move(Vector2 delta) {
    bool hadCollision = false;

    pos.x += delta.x;
    if (collides()) hadCollision = true;
    while (collides() == 1) pos.x = pos.x - (delta.x < 0 ? -1 : 1);

    pos.y += delta.y;
    if (collides()) hadCollision = true;
    while (collides() == 1) pos.y = pos.y - (delta.y < 0 ? -1 : 1);

    return hadCollision;
}
