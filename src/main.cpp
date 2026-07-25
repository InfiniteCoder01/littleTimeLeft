#include <algorithm>
#include <raylib.h>
#include <raymath.h>
#include <string>
#include "level.h"
#include "entity/entity.h"

template<typename... Args>
inline std::string format(const char *const fmt, Args... args) {
  char buf[snprintf(nullptr, 0, fmt, args...) + 1];
  sprintf(buf, fmt, args...);
  return buf;
}

int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "TODO: TITLE");
    textures.player = LoadTexture("assets/player.png");
    textures.scarf = LoadTexture("assets/scarf.png");
    textures.bGreen = LoadTexture("assets/bullets/green.png");
    textures.bRed = LoadTexture("assets/bullets/red.png");
    textures.bSpike = LoadTexture("assets/bullets/spike.png");
    textures.enemyCube = LoadTexture("assets/enemies/cube.png");
    textures.enemyBall = LoadTexture("assets/enemies/ball.png");
    textures.shadowEllipse = LoadTexture("assets/shadows/ellipse.png");
    loadLevel();

    float timeScale = 1.0;
    Camera2D camera = {.target = player.pos + player.size / 2, .rotation = 0.0f, .zoom = 1.0f};
    while (!WindowShouldClose()) {
        const auto dt = GetFrameTime() * timeScale;
        timer -= dt;
        if (timer <= 0.0) player.health = -1.0;

        {
            const auto t = pow(1 - 0.999, dt);
            camera.target = camera.target * t + (player.pos + player.size / 2) * (1 - t);
            camera.offset = Vector2 {(float)GetScreenWidth(), (float)GetScreenHeight()} / 2;
            mouse = GetScreenToWorld2D(GetMousePosition(), camera);
        }

        player.update(dt);
        for (auto &enemy : enemies) enemy.update(dt);
        for (auto &bullet : bullets) bullet.update(dt);

        enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [&](const auto &enemy) {
            if (enemy.health <= 0) {
                timer += 5.0;
                return true;
            }
            return false;
        }), enemies.end());
        bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const auto &bullet) {
            return bullet.health <= 0;
        }), bullets.end());
        if (player.health <= 0)
            loadLevel();

        BeginDrawing();
        ClearBackground(GetColor(0x686f99ff));

        BeginMode2D(camera);
        DrawTexture(levelTexture, 0, 0, WHITE);
        for (const auto &enemy : enemies) enemy.drawShadow();
        for (const auto &enemy : enemies) enemy.draw();
        player.draw();
        for (const auto &bullet : bullets) bullet.draw();
        EndMode2D();

        {
            const auto sTimer = format("%.01f", timer);
            const auto posX = (GetRenderWidth() - MeasureText(sTimer.c_str(), 60)) / 2;
            auto color = GREEN;
            if (timer < 1.0) color = RED, timeScale = 0.25;
            else if (timer < 5.0) color = YELLOW, timeScale = 0.5;
            else color = GREEN, timeScale = 1.0;
            for (int dx = -5; dx <= 5; dx += 5)
                for (int dy = -5; dy <= 5; dy += 5)
                    DrawText(sTimer.c_str(), posX + dx, 20 + dy, 60, color);
            DrawText(sTimer.c_str(), posX, 20, 60, RAYWHITE);
        }
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
