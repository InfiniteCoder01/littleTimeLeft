#include <raylib.h>
#include "entity.h"
#include "level.h"
#include "raylib.h"

std::vector<Bullet> bullets;

void Bullet::update(float dt) {
    if (move({vel.x * dt, 0})) {
        vel.x *= -1;
        health--;
    }
    if (move({0, vel.y * dt})) {
        vel.y *= -1;
        health--;
    }

    if (enemy) {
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
    static Texture2D red = {0}, green;
    if (!red.width) {
        red = LoadTexture("assets/bullet_red.png");
        green = LoadTexture("assets/bullet_green.png");
    }

    const auto texture = enemy ? red : green;
    const auto radius = 15;
    DrawTexturePro(
        texture,
        {0, 0, (float)texture.width, (float)texture.height},
        {pos.x + size.x / 2, pos.y + size.y / 2, size.x, size.y},
        {size.x / 2, size.y / 2},
        GetTime() * 300,
        WHITE
    );
}
