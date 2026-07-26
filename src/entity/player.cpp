#include "entity.h"
#include "level.h"
#include "raymath.h"
#include <rlgl.h>

void Player::onBulletHit(Bullet &bullet) {
    if (bullet.type != Bullet::bGreen) {
        PlaySound(sounds.playerHurt);
        health -= 0.1;
        bullet.kill();
    }
}

void Player::update(float dt) {
    health += (Vector2LengthSqr(vel) < 160 ? 0.1 : 0.03) * dt;
    health = fmin(health, 1);
    const auto up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP) || IsKeyDown(KEY_K);
    const auto down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_J);
    const auto left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_H);
    const auto right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_L);
    const Vector2 joy = { (float)(right - left), (float)(down - up) };

    moveAccelerate(Vector2Normalize(joy) * 400, dt);

    {
        const auto t = pow(1 - 0.99999, dt);
        Vector2 last = {0.37, -0.45};
        if (mouse.x > center().x) last.x = -last.x;
        last = pos + last * size;
        for (auto &joint : scarf) {
            if (Vector2Distance(last, joint) > 60)
                joint = joint * t + (last + Vector2Normalize(joint - last) * 60) * (1 - t);
            last = joint;
        }
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && cooldown >= 1.f) {
        shoot(Vector2Normalize(mouse - center()) * size.x / 2, vel * 0.6, Bullet::bGreen);
        cooldown = 0.0;
    } else cooldown = fmin(cooldown + dt * 6, 1.f);
}

void Player::draw() const {
    const auto dir = Vector2Normalize(mouse - center()) * size.x / 2;
    const auto flip = dir.x > 0;
    const auto tint = ColorLerp(RED, RAYWHITE, health);
    pushWiggleFromVel();

    {
        const int segments = sizeof(scarf) / sizeof(scarf[0]);
        Vector2 seam0[2] = {{0.27, -0.55}, {0.48, -0.31}};
        if (flip) {
            for (auto &v : seam0) v.x = -v.x - 0.05, v.y += 0.042;
            std::swap(seam0[0], seam0[1]);
        }
        for (auto &v : seam0) v = pos + v * size;
        const auto width = Vector2Distance(seam0[0], seam0[1]) * 2;

        rlSetTexture(textures.scarf.id);
        rlBegin(RL_QUADS);
        rlColor4ub(tint.r, tint.g, tint.b, tint.a);
        for (int i = 0; i < segments; i++) {
            const auto center0 = (seam0[0] + seam0[1]) / 2;
            const auto center1 = scarf[i];
            const auto center2 = i + 1 < segments ? scarf[i + 1] : center1 * 2 - center0;
            const auto normal = Vector2Normalize((
                Vector2Normalize(Vector2Rotate(center1 - center0, 90.0)) +
                Vector2Normalize(Vector2Rotate(center2 - center1, 90.0))
            ) / 2);

            const Vector2 seam1[2] = {center1 - normal * width / 2, center1 + normal * width / 2};

            rlTexCoord2f((float)i / segments, 0);
            rlVertex2f(seam0[0].x, seam0[0].y);
            rlTexCoord2f((float)i / segments, 1);
            rlVertex2f(seam0[1].x, seam0[1].y);
            rlTexCoord2f((i + 1.0) / segments, 1);
            rlVertex2f(seam1[1].x, seam1[1].y);
            rlTexCoord2f((i + 1.0) / segments, 0);
            rlVertex2f(seam1[0].x, seam1[0].y);

            seam0[0] = seam1[0];
            seam0[1] = seam1[1];
        }

        rlEnd();
        rlSetTexture(0);
    }

    drawSpriteCentered(enemiesRemaining <= 0 ? textures.happy : textures.player, flip, tint);
    rlPopMatrix();
    drawBulletOffset(dir, cooldown, false);
}

