#include "entity.h"
#include "level.h"
#include <rlgl.h>

Textures textures;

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

bool Entity::moveAccelerate(Vector2 targetVelocity, float dt) {
    const auto t = pow(1 - 0.999, dt);
    vel = vel * t + targetVelocity * (1 - t);
    return move(vel * dt);
}

void Entity::shoot(Vector2 dir, Vector2 vel, int type) const {
    dir = Vector2Rotate(dir, GetRandomValue(-5, 5) * DEG2RAD);
    bullets.emplace_back(
        center() + dir,
        Vector2Normalize(dir) * 300 + vel,
        atan2(dir.y, dir.x) * RAD2DEG,
        (Bullet::Type)type
    );
}

void Entity::pushWiggle(float scale, float angle) const {
    const auto dx = pos.x + size.x / 2, dy = pos.y + size.y;
    rlPushMatrix();
    rlTranslatef(dx, dy, 0);
    rlScalef(1, scale, 1);
    rlRotatef(angle, 0, 0, -1);
    rlTranslatef(-dx, -dy, 0);
}

void Entity::pushWiggleFromVel() const {
    const auto t = timer + (size_t)this % 10000;
    const auto sp = Vector2Length(vel) / 300;
    const Vector2 idle = {0.95f + sin(t * 2) * 0.05f, sin(t) * 2};
    const Vector2 walk = {0.9f + sin(t * 12) * 0.1f, sin(t * 15) * 4};
    Vector2 anim = Vector2Lerp(idle, walk, fmin(Vector2Length(vel) / 70, 1));
    pushWiggle(anim.x, anim.y);
}

void Entity::drawSpriteCentered(Texture tex, bool flip, Color tint, float centerScale) const {
    const auto scale = size.y / tex.height * centerScale;
    auto tl = center() - Vector2{(float)tex.width, (float)tex.height} / 2 * scale;
    DrawTexturePro(
        tex,
        {0, 0, tex.width * (flip ? -1.f : 1.f), (float)tex.height},
        {tl.x, tl.y, tex.width * scale, tex.height * scale},
        {0, 0},
        0.0,
        tint
    );
}

void Entity::drawBulletOffset(Vector2 dir, float alpha, bool enemy) const {
    const auto pos = center() + dir * alpha;
    const auto ang = atan2(dir.y, dir.x) * RAD2DEG;
    const auto tex = enemy ? textures.bRed : textures.bGreen;
    DrawTexturePro(
        tex,
        {0, 0, (float)tex.width, (float)tex.height},
        {pos.x + Bullet::width / 2.f, pos.y + Bullet::width / 2.f, Bullet::width, Bullet::width},
        {Bullet::width / 2.f, Bullet::width / 2.f},
        ang,
        {255, 255, 255, (unsigned char)(alpha * 255)}
    );
}
