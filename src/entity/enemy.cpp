#include "entity.h"
#include "level.h"
#include "raylib.h"
#include <rlgl.h>

void Enemy::update(float dt) {
    const auto distanceToTarget = Vector2Distance(pos, player.pos);

    if (cooldown >= 1.f) { // Fire
        if (type == eCube)
            shoot(Vector2Normalize(player.pos - center()) * size.x / 2, {0, 0}, Bullet::bRed);
        else if (type == eBall) {
            const auto count = 16;
            const auto offset = GetRandomValue(0, 360) * DEG2RAD;
            for (int i = 0; i < count; i++) {
                const auto alpha = PI * 2 * i / count + offset;
                const auto dir = Vector2 { sin(alpha), cos(alpha) };
                shoot(dir * size.x / 2, {0, 0}, Bullet::bSpike);
            }
        }

        cooldown = 0.0;
    } else if (distanceToTarget < 800) {
        if (type == eBall) cooldown = fmin(cooldown + dt * 0.3, 1.f);
        else cooldown = fmin(cooldown + dt, 1.f);
    }
    
    if (type == eCube && distanceToTarget > 120 && distanceToTarget < 1000)
        moveAccelerate(Vector2Normalize(player.pos - pos) * 80, dt);
    else moveAccelerate({0, 0}, dt);

    if (CheckCollisionRecs(player.rect(), rect())) player.health = 0.0;
}

void Enemy::draw() const {
    const auto flip = player.pos.x > center().x;
    const auto tint = ColorLerp(RED, RAYWHITE, health / maxHealth);

    if (type == eCube) {
        pushWiggleFromVel();
        drawSpriteCentered(textures.enemyCube, flip, tint);
        rlPopMatrix();
        drawBulletOffset(Vector2Normalize(player.center() - center()) * size.x / 2, cooldown, true);
    } else if (type == eBall) {
        float scale = 1.0;
        const auto rampDown = 0.03;
        if (cooldown < rampDown) scale += (1 - cooldown / rampDown) * 0.2;
        else scale += (cooldown - rampDown) / (1 - rampDown) * 0.2;
        drawSpriteCentered(textures.enemyBall, flip, tint, scale);
    }
}

void Enemy::drawShadow() const {
    if (type != eBall) return;
    float centerScale = 1.0;
    const auto rampDown = 0.03;
    if (cooldown < rampDown) centerScale += (1 - cooldown / rampDown) * 0.2;
    else centerScale += (cooldown - rampDown) / (1 - rampDown) * 0.2;

    const auto scale = size.x / textures.shadowEllipse.width;
    const auto bm = pos + size * Vector2 {0.5, centerScale};
    const auto tl = bm - Vector2 {textures.shadowEllipse.width / 2.f, (float)textures.shadowEllipse.height} * scale * centerScale * centerScale;
    DrawTextureEx(textures.shadowEllipse, tl, 0.0, scale * centerScale * centerScale, WHITE);
}
