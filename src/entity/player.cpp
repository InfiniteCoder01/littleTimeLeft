#include "entity.h"
#include "level.h"
#include "raylib.h"
#include <rlgl.h>

void Player::update(float dt) {
    health += 0.03 * dt;
    const auto up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP) || IsKeyDown(KEY_K);
    const auto down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_J);
    const auto left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_H);
    const auto right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_L);
    const Vector2 joy = { (float)(right - left), (float)(down - up) };

    const auto speed = 300.0f;
    const auto t = pow(1 - 0.999, dt);
    vel = vel * t + Vector2Normalize(joy) * speed * (1 - t);
    move(vel * dt);

    {
        const auto t = 0; pow(1 - 0.99999999, dt);
        Vector2 last = {0.87, 0.55};
        if (mouse.x > center().x) last.x = 1.0 - last.x;
        last = pos + last * size;
        for (auto &joint : scarf) {
            if (Vector2Distance(last, joint) > 60)
                joint = joint * t + (last + Vector2Normalize(joint - last) * 60) * (1 - t);
            last = joint;
        }
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        auto dir = Vector2Normalize(mouse - center());
        dir += Vector2 { dir.y, -dir.x } * GetRandomValue(-100, 100) / 1000.0;
        bullets.emplace_back(
            center() + dir * size.x / 2 * 1.7,
            dir * 300 + vel * 0.6,
            false
        );
    }
}

void Player::draw() const {
    const auto dir = Vector2Normalize(mouse - center()) * size.x / 2;
    const auto flip = dir.x > 0;
    const auto tint = ColorLerp(RED, RAYWHITE, health);

    static Texture2D tPlayer = {0}, tScarf;
    if (!tPlayer.width) {
        tPlayer = LoadTexture("assets/player.png");
        tScarf = LoadTexture("assets/scarf.png");
    }

    {
        const int segments = sizeof(scarf) / sizeof(scarf[0]);
        Vector2 seam0[2] = {{0.77, 0.45}, {0.98, 0.69}};
        if (flip) {
            for (auto &v : seam0) v.x = 0.98 - v.x, v.y += 0.04;
            std::swap(seam0[0], seam0[1]);
        }
        for (auto &v : seam0) v = pos + v * size;
        const auto width = Vector2Distance(seam0[0], seam0[1]) * 2;

        rlSetTexture(tScarf.id);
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

    DrawTexturePro(
        tPlayer,
        {0, 0, tPlayer.width * (flip ? -1.f : 1.f), (float)tPlayer.height},
        {pos.x, pos.y, size.x, size.y},
        {0, 0},
        0.0,
        tint
    );

    DrawLineEx(center() + dir * 0.7, center() + dir * 1.6, 10, LIGHTGRAY);
}

