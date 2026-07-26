#include <raylib.h>
#include "entity.h"
#include "level.h"
#include "raylib.h"

std::vector<Bullet> bullets;

void Bullet::onBulletHit(Bullet &bullet) {
    // if ((type == bGreen) != (bullet.type == bGreen)) {
    //     kill();
    //     bullet.kill();
    // }
}

void Bullet::update(float dt) {
    health -= dt * 0.15;
    if (type == bSpike) angle = atan2(vel.y, vel.x) * RAD2DEG + 90;
    else angle += dt * 600;
    if (move({vel.x * dt, 0})) {
        vel.x *= -1;
        health--;
        SetSoundVolume(sounds.click, fmin(80.0 / Vector2Distance(pos, player->pos), 1.f) * (type == bGreen ? 1 : 0.5));
        PlaySound(sounds.click);
    }
    if (move({0, vel.y * dt})) {
        vel.y *= -1;
        health--;
        SetSoundVolume(sounds.click, fmin(80.0 / Vector2Distance(pos, player->pos), 1.f) * (type == bGreen ? 1 : 0.5));
        PlaySound(sounds.click);
    }

    for (auto &object : objects) {
        if (CheckCollisionRecs(hitbox(), object->hitbox()))
            object->onBulletHit(*this);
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
        {pos.x, pos.y - size.y / 2, size.x, size.y},
        {size.x / 2, size.y / 2},
        angle,
        WHITE
    );
}
