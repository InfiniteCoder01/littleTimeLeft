#include <raylib.h>
#include "entity.h"
#include "level.h"
#include "raylib.h"

std::vector<Bullet> bullets;

void Bullet::update(float dt) {
    if (type == bSpike) angle = atan2(vel.y, vel.x) * RAD2DEG + 90;
    else angle += dt * 600;
    if (move({vel.x * dt, 0})) {
        vel.x *= -1;
        health--;
    }
    if (move({0, vel.y * dt})) {
        vel.y *= -1;
        health--;
    }

    if (type != bGreen) {
        if (CheckCollisionRecs(rect(), player.rect())) {
            player.health -= 0.1;
            health = 0;
        }
        return;
    }
    for (auto &enemy : enemies) {
        if (CheckCollisionRecs(rect(), enemy.rect())) {
            enemy.health -= 0.2;
            health = 0;
        }
    }
}

void Bullet::draw() const {
    Texture2D texture;
    if (type == bGreen) texture = textures.bGreen;
    else if (type == bRed) texture = textures.bRed;
    else if (type == bSpike) texture = textures.bSpike;
    const auto radius = 15;
    DrawTexturePro(
        texture,
        {0, 0, (float)texture.width, (float)texture.height},
        {pos.x + size.x / 2, pos.y + size.y / 2, size.x, size.y},
        {size.x / 2, size.y / 2},
        angle,
        WHITE
    );
}
