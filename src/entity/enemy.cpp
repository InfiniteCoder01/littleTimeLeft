#include "entity.h"
#include "level.h"
#include <rlgl.h>

void Enemy::onBulletHit(Bullet &bullet) {
    if (bullet.type == Bullet::bGreen) {
        PlaySound(sounds.hurt);
        health -= 0.4 * (1 + fmax(Vector2Length(bullet.vel) - 400, 0) * 0.001);
        bullet.kill();
    }
}

void Enemy::onDeath() {
    PlaySound(sounds.boom);
    if (type == eBall) timer += 8, player->health += 0.15;
    else timer += timer < 5 ? 2 : 1; // player->health += 0.05;
}

void Enemy::update(float dt) {
    enemiesRemaining++;
    const auto distanceToTarget = Vector2Distance(pos, player->pos);

    if (cooldown >= 1.f) { // Fire
        if (type == eCube)
            shoot(Vector2Normalize(player->center() - center()) * size.x / 2, {0, 0}, Bullet::bRed);
        else if (type == eBall) {
            const auto count = 8;
            const auto offset = GetRandomValue(0, 360) * DEG2RAD;
            for (int i = 0; i < count; i++) {
                const auto alpha = PI * 2 * i / count + offset;
                const auto dir = Vector2 {sin(alpha), cos(alpha)};
                shoot(dir * size.x / 2, {0, 0}, Bullet::bSpike);
            }
        }

        cooldown = 0.0;
    } else if (distanceToTarget < 800) {
        if (type == eBall) cooldown = fmin(cooldown + dt * 0.5, 1.f);
        else cooldown = fmin(cooldown + dt, 1.f);
    }
    
    if (type == eCube && distanceToTarget > 120 && distanceToTarget < 1000)
        moveAccelerate(Vector2Normalize(player->pos - pos) * 80, dt);
    else moveAccelerate({0, 0}, dt);

    if (CheckCollisionRecs(player->hitbox(), hitbox())) player->health -= dt * 0.2;
}

void Enemy::draw() const {
    const auto flip = player->pos.x > pos.x;
    const auto tint = ColorLerp(RED, RAYWHITE, health / maxHealth);

    if (type == eCube) {
        pushWiggleFromVel();
        drawSpriteCentered(textures.enemyCube, flip, tint);
        rlPopMatrix();
        drawBulletOffset(Vector2Normalize(player->center() - center()) * size.x / 2, cooldown, true);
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
    const auto tl = pos - Vector2 {(float)textures.shadowEllipse.width, (float)textures.shadowEllipse.height} / 2 * scale * centerScale * centerScale;
    DrawTextureEx(textures.shadowEllipse, tl, 0.0, scale * centerScale * centerScale, WHITE);
}
