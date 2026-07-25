#include <algorithm>
#include <raylib.h>
#include <raymath.h>
#include <string>
#include "level.h"
#include "entity/entity.h"
#include "raylib.h"

template<typename... Args>
inline std::string format(const char *const fmt, Args... args) {
  char buf[snprintf(nullptr, 0, fmt, args...) + 1];
  sprintf(buf, fmt, args...);
  return buf;
}

static void progressScreen(const char *text, float progress) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText(text, (GetScreenWidth() - MeasureText(text, 60)) / 2, GetScreenHeight() / 8, 60, GRAY);

    int left = GetScreenWidth() / 4;
    int right = GetScreenWidth() * 3 / 4;
    int top = GetScreenHeight() * 5 / 8;
    int bottom = GetScreenHeight() * 6 / 8;
    DrawRectangleLinesEx({
        left - 5.f, top - 5.f,
        right - left + 10.f, bottom - top + 10.f
    }, 3, GRAY);
    DrawRectangle(
        left, top,
        (right - left) * progress, bottom - top,
        GRAY
    );
    EndDrawing();
}

int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "TODO: TITLE");
    {
        const std::pair<Texture2D &, const char *> texturesToLoad[] = {
            {textures.player, "assets/player.png"},
            {textures.scarf, "assets/scarf.png"},
            {textures.bGreen, "assets/bullets/green.png"},
            {textures.bRed, "assets/bullets/red.png"},
            {textures.bSpike, "assets/bullets/spike.png"},
            {textures.enemyCube, "assets/enemies/cube.png"},
            {textures.enemyBall, "assets/enemies/ball.png"},
            {textures.shadowEllipse, "assets/shadows/ellipse.png"},
        };
        const auto nTextures = sizeof(texturesToLoad) / sizeof(texturesToLoad[0]);

        for (int i = 0; i < nTextures; i++) {
            progressScreen("Loading...", (float)i / nTextures);
            texturesToLoad[i].first = LoadTexture(texturesToLoad[i].second);
        }
        progressScreen("Loading...", 1.0);
    }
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
        player.draw();
        for (const auto &enemy : enemies) enemy.draw();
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
