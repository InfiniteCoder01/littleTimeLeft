#include "entity.h"
#include "level.h"
#include "raylib.h"
#include <string.h>
#include <rlgl.h>

Textures textures;
Sounds sounds;

Texture2D Visual::texture() const {
    if (type == vTires2) return textures.visTires2;
    else if (type == vTires3) return textures.visTires3;
    else if (type == vTires4) return textures.visTires4;
    else if (type == vGoblin) return textures.visGoblin;
    else if (type == vCarW) return textures.visCarW;
    else if (type == vCarR) return textures.visCarR;
    else if (type == vCarG) return textures.visCarG;
    return {0};
}

void Visual::draw() const {
    DrawTextureEx(texture(), pos - Vector2 {texture().width * scale / 2, texture().height * scale}, 0.0, scale, WHITE);
    // DrawRectangleLinesEx(hitbox(), 2, RED);
}

void Visual::drawShadow() const {
    Texture2D shadow;
    if (type == vTires2) shadow = textures.shadowTires2;
    else if (type == vTires3) shadow = textures.shadowTires3;
    else if (type == vTires4) shadow = textures.shadowTires4;
    else if (type == vGoblin) shadow = textures.shadowTires3;
    else if (type == vCarW) shadow = textures.shadowCar;
    else if (type == vCarR) shadow = textures.shadowCar;
    else if (type == vCarG) shadow = textures.shadowCar;

    const auto bl = pos - Vector2 {texture().width * scale / 2, 0};
    if (getTile(bl + Vector2{shadow.width * scale, -shadow.height * scale}) == '#') return;
    DrawTextureEx(shadow, bl + Vector2 {20, -shadow.height * scale}, 0.0, scale, WHITE);
}

bool Entity::collides() const {
    const auto t1 = getTile(pos + size * Vector2 {-0.5, 0});
    const auto t2 = getTile(pos + size * Vector2 {0.5, 0});
    if (strchr("#X", t1) || strchr("#X", t2)) return true;
    for (const auto &object : objects)
        if (object->collideable() && CheckCollisionRecs({pos.x - size.x / 2, pos.y, size.x, 1}, object->hitbox())) return true;
    return false;
}

bool Entity::move(Vector2 delta) {
    bool hadCollision = false;

    if (collides()) {
        for (int delta = 1; delta < 100; delta++) {
            for (const Vector2 dir : (Vector2 []) {{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}}) {
                pos += dir * delta;
                if (!collides()) break;
                pos -= dir * delta;
            }
            if (!collides()) break;
        }
    }

    pos.x += delta.x;
    if (collides()) hadCollision = true;
    while (collides() == 1) pos.x = pos.x - (delta.x < 0 ? -1 : 1);

    pos.y += delta.y;
    if (collides()) hadCollision = true;
    while (collides() == 1) pos.y = pos.y - (delta.y < 0 ? -1 : 1);

    return hadCollision;
}

bool Entity::moveAccelerate(Vector2 targetVelocity, float dt) {
    const auto t = pow(1 - 0.9999, dt);
    vel = vel * t + targetVelocity * (1 - t);
    return move(vel * dt);
}

void Entity::shoot(Vector2 dir, Vector2 vel, int type) const {
    dir = Vector2Rotate(dir, GetRandomValue(-5, 5) * DEG2RAD);
    objectQueue.emplace_back(new Bullet(
        center() + dir,
        Vector2Normalize(dir) * 400 + vel,
        atan2(dir.y, dir.x) * RAD2DEG,
        (Bullet::Type)type
    ));
}

void Entity::pushWiggle(float scale, float angle) const {
    rlPushMatrix();
    rlTranslatef(pos.x, pos.y, 0);
    rlScalef(1, scale, 1);
    rlRotatef(angle, 0, 0, -1);
    rlTranslatef(-pos.x, -pos.y, 0);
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
        {pos.x, pos.y, Bullet::width, Bullet::width},
        {Bullet::width / 2.f, Bullet::width / 2.f},
        ang,
        {255, 255, 255, (unsigned char)(alpha * 255)}
    );
}
