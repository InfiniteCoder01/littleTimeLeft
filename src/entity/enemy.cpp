#include "entity.h"
#include "level.h"

void Enemy::update(float dt) {
    const auto distanceToTarget = Vector2Distance(pos, player.pos);

    if (distanceToTarget < 200) cooldown -= dt;
    if (cooldown <= 0.0) { // Fire
        const auto center = pos + size / 2;
        const auto count = 8;
        const auto offset = GetRandomValue(0, 1000) * PI * 2 / 1000.0f;
        for (int i = 0; i < count; i++) {
            const auto alpha = PI * 2 * i / count + offset;
            const auto dir = Vector2 { sin(alpha), cos(alpha) };
            bullets.emplace_back(
                center + dir * size.x / 2 * 1.5,
                dir * 100,
                true
            );
        }

        cooldown = 1.0;
    }
    
    if (distanceToTarget > 50 && distanceToTarget < 400)
        move(Vector2Normalize(player.pos - pos) * 50 * dt);

    if (CheckCollisionRecs(player.rect(), rect())) player.health = 0.0;
}

void Enemy::draw() const {
    DrawRectangleV(pos, size, MAROON);
}

