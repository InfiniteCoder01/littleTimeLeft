#include "entity.h"
#include "level.h"
#include "raylib.h"

void Enemy::update(float dt) {
    const auto distanceToTarget = Vector2Distance(pos, player.pos);

    if (distanceToTarget < 800) cooldown -= dt;
    if (cooldown <= 0.0) { // Fire
        const auto center = pos + size / 2;
        const auto count = 8;
        const auto offset = GetRandomValue(0, 1000) * PI * 2 / 1000.0f;
        for (int i = 0; i < count; i++) {
            const auto alpha = PI * 2 * i / count + offset;
            const auto dir = Vector2 { sin(alpha), cos(alpha) };
            bullets.emplace_back(
                center + dir * size.x / 2 * 1.5,
                dir * 300,
                true
            );
        }

        cooldown = 1.0;
    }
    
    if (distanceToTarget > 120 && distanceToTarget < 1000)
        move(Vector2Normalize(player.pos - pos) * 80 * dt);

    if (CheckCollisionRecs(player.rect(), rect())) player.health = 0.0;
}

void Enemy::draw() const {
    static Texture2D cube = {0};
    if (!cube.width) {
        cube = LoadTexture("assets/enemy_cube.png");
    }

    const auto scale = size.y / cube.height;
    const auto flip = player.pos.x > center().x;
    auto tl = pos;
    tl.x += size.x / 2 - cube.width * scale / 2;
    DrawTexturePro(
        cube,
        {0, 0, cube.width * (flip ? -1.f : 1.f), (float)cube.height},
        {tl.x, tl.y, cube.width * scale, cube.height * scale},
        {0, 0},
        0.0,
        ColorLerp(RED, RAYWHITE, health)
    );
}

