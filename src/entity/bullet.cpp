#include <raylib.h>
#include "entity.h"
#include "level.h"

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
        if (CheckCollisionPointRec(pos, player.rect())) {
            player.health -= 0.1;
            health = 0;
        }
        return;
    }
    for (auto &enemy : enemies) {
        if (CheckCollisionPointRec(pos, enemy.rect())) {
            enemy.health -= 0.2;
            health = 0;
        }
    }
}

void Bullet::draw() const {
    DrawCircleV(pos, 5, enemy ? RED : YELLOW);
}
