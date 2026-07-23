#include "entity.h"
#include "level.h"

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
    const auto center = pos + size / 2;

    {
        const auto t = 0; pow(1 - 0.99999999, dt);
        auto last = pos + Vector2 {mouse.x > center.x ? 0 : size.x, 30};
        for (auto &joint : scarf) {
            if (Vector2Distance(last, joint) > 20)
                joint = joint * t + (last + Vector2Normalize(joint - last) * 20) * (1 - t);
            last = joint;
        }
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        auto dir = Vector2Normalize(mouse - center);
        dir += Vector2 { dir.y, -dir.x } * GetRandomValue(-100, 100) / 500.0;
        bullets.emplace_back(
            center + dir * size.x / 2 * 1.5,
            dir * 100 + vel * 0.6,
            false
        );
    }
}

void Player::draw() const {
    DrawRectangleV(pos, size, ColorLerp(RED, RAYWHITE, health));
    const auto center = pos + size / 2;
    const auto dir = Vector2Normalize(mouse - center) * size.x / 2;
    DrawLineEx(center + dir * 0.7, center + dir * 1.6, 10, LIGHTGRAY);

    {
        auto last = pos + Vector2 {mouse.x > center.x ? 0 : size.x, 30};
        for (const auto joint : scarf) {
            DrawLineEx(last, joint, 10, GREEN);
            last = joint;
        }
    }
}

