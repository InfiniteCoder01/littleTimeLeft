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

void draw(Camera2D camera) {
    BeginMode2D(camera);

    drawLevel(camera);
    std::sort(objects.begin(), objects.end(), [] (const auto &a, const auto &b) {
        return a-> pos.y < b->pos.y;
    });
    for (const auto &object : objects) object->drawShadow();
    for (const auto &object : objects) object->draw();
    EndMode2D();

    {
        const auto sTimer = format("%.01f", timer);
        const auto posX = (GetScreenWidth() - MeasureText(sTimer.c_str(), 60)) / 2;
        auto color = GREEN;
        if (timer < 1.0) color = RED;
        else if (timer < 5.0) color = YELLOW;
        else color = GREEN;
        for (int dx = -5; dx <= 5; dx += 5)
            for (int dy = -5; dy <= 5; dy += 5)
                DrawText(sTimer.c_str(), posX + dx, 20 + dy, 60, color);
        DrawText(sTimer.c_str(), posX, 20, 60, RAYWHITE);
    }

    const auto sEnemies = format("Enemies remaining: %d", enemiesRemaining);
    DrawText(sEnemies.c_str(), GetScreenWidth() - MeasureText(sEnemies.c_str(), 30) - 20, 20, 30, RAYWHITE);
}

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 720, "Little time left!");
    {
        const std::pair<Texture2D &, const char *> texturesToLoad[] = {
            {textures.background, "assets/background.png"},
            {textures.tiles, "assets/tiles.png"},
            {textures.player, "assets/player.png"},
            {textures.happy, "assets/happy.png"},
            {textures.scarf, "assets/scarf.png"},

            {textures.bGreen, "assets/bullets/green.png"},
            {textures.bRed, "assets/bullets/red.png"},
            {textures.bSpike, "assets/bullets/spike.png"},

            {textures.enemyCube, "assets/enemies/cube.png"},
            {textures.enemyBall, "assets/enemies/ball.png"},

            {textures.visTires2, "assets/visual/tires2.png"},
            {textures.visTires3, "assets/visual/tires3.png"},
            {textures.visTires4, "assets/visual/tires4.png"},
            {textures.visGoblin, "assets/visual/goblin.png"},
            {textures.visCarW, "assets/visual/carW.png"},
            {textures.visCarR, "assets/visual/carR.png"},
            {textures.visCarG, "assets/visual/carG.png"},

            {textures.shadowEllipse, "assets/shadows/ellipse.png"},
            {textures.shadowTires2, "assets/shadows/tires2.png"},
            {textures.shadowTires3, "assets/shadows/tires3.png"},
            {textures.shadowTires4, "assets/shadows/tires4.png"},
            {textures.shadowCar, "assets/shadows/car.png"},

            {textures.titleScreen, "assets/title/background.png"},
            {textures.buttonPlayRed, "assets/title/playRed.png"},
            {textures.buttonPlayYellow, "assets/title/playYellow.png"},
            {textures.buttonAuthors, "assets/title/authors.png"},
            {textures.buttonSkin, "assets/title/skin.png"},
        };
        const auto nTextures = sizeof(texturesToLoad) / sizeof(texturesToLoad[0]);

        for (int i = 0; i < nTextures; i++) {
            progressScreen("Loading...", (float)i / nTextures);
            texturesToLoad[i].first = LoadTexture(texturesToLoad[i].second);
        }
        progressScreen("Loading...", 1.0);

        InitAudioDevice();
        sounds.click = LoadSound("assets/click.wav");
        sounds.hurt = LoadSound("assets/hurt.wav");
        sounds.playerHurt = LoadSound("assets/playerHurt.wav");
        sounds.boom = LoadSound("assets/boom.wav");
        sounds.loose = LoadSound("assets/loose.wav");
    }

    float bPlayScale = 1, bAuthorsScale = 1, bSkinScale = 1;
    while (true) {
        if (WindowShouldClose()) {
            CloseWindow();
            return 0;
        }

        const auto center = Vector2 {(float)GetScreenWidth(), (float)GetScreenHeight()} / 2;

        const bool bPlayFocused = Vector2Distance(GetMousePosition(), center) < textures.buttonPlayRed.width * 0.2 / 2;
        const bool bAuthorsFocused = Vector2Distance(GetMousePosition(), center - Vector2 {220, 0}) < textures.buttonAuthors.width * 0.2 / 2;
        const bool bSkinFocused = Vector2Distance(GetMousePosition(), center + Vector2 {220, 0}) < textures.buttonSkin.width * 0.2 / 2;

        const auto t = pow(1 - 0.99, GetFrameTime());
        bPlayScale = bPlayScale * t + (bPlayFocused ? 1.3 : 1) * (1 - t);
        bAuthorsScale = bAuthorsScale * t + (bAuthorsFocused ? 1.3 : 1) * (1 - t);
        bSkinScale = bSkinScale * t + (bSkinFocused ? 1.3 : 1) * (1 - t);
        if (bPlayFocused && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) break;

        BeginDrawing();
        const auto scale = fmax((float)GetScreenWidth() / textures.titleScreen.width, (float)GetScreenHeight() / textures.titleScreen.height);
        DrawTextureEx(textures.titleScreen, center - Vector2 {(float)textures.titleScreen.width, (float)textures.titleScreen.height} * scale / 2, 0.0, scale, WHITE);

        const auto drawButton = [=](Texture texture, const int delta, float scale) {
            scale *= 0.2;
            DrawTextureEx(
                texture,
                center + Vector2 {(float)delta, 0} - Vector2 {(float)texture.width, (float)texture.height} * scale / 2,
                0.0,
                scale,
                WHITE
            );
        };

        drawButton(bPlayFocused && IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? textures.buttonPlayYellow : textures.buttonPlayRed, 0, bPlayScale);
        drawButton(textures.buttonAuthors, -220, bAuthorsScale);
        drawButton(textures.buttonSkin, 220, bSkinScale);

        EndDrawing();
    }
    
    loadLevel();

    float timeScale = 1.0;
    Camera2D camera = {.target = player->pos + player->size / 2, .rotation = 0.0f, .zoom = 1.0f};
    SetExitKey(KEY_NULL);
    float winTimer = 0;
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) {
            bool shouldClose = false;
            while (!shouldClose) {
                BeginDrawing();
                draw(camera);
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0, 0, 0, 42});
                DrawText("Paused", (GetScreenWidth() - MeasureText("Paused", 60)) / 2, (GetScreenHeight() - 60) / 2, 60, RAYWHITE);
                EndDrawing();
                shouldClose = WindowShouldClose();
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) break;
            }
            if (shouldClose) break;
        }

        else if (timer < 1.0) timeScale = 0.25;
        else if (timer < 5.0) timeScale = 0.5;
        else timeScale = 1.0;
        sounds.adjustSpeed(timeScale);
        const auto dt = GetFrameTime() * timeScale;
        if (enemiesRemaining > 0) timer -= dt;
        if (timer <= 0.0) player->kill();

        {
            const auto t = pow(1 - 0.999, dt);
            camera.target = camera.target * t + Vector2Lerp(player->center(), mouse, 0.2) * (1 - t);
            camera.offset = Vector2 {(float)GetScreenWidth(), (float)GetScreenHeight()} / 2;
            camera.offset += {fmod(camera.target.x, 1.f) + 0.5f, fmod(camera.target.y, 1.f) + 0.5f};
            mouse = GetScreenToWorld2D(GetMousePosition(), camera);
        }

        camera.zoom = camera.zoom * pow(1.1, GetMouseWheelMove());

        enemiesRemaining = 0;
        for (auto &object : objects) object->update(dt);
        objects.insert(objects.end(),
                       std::make_move_iterator(objectQueue.begin()),
                       std::make_move_iterator(objectQueue.end()));
        objectQueue.clear();
        objects.erase(std::remove_if(objects.begin(), objects.end(), [&](const auto &object) {
            if (object->health <= 0) {
                object->onDeath();
                return true;
            }
            return false;
        }), objects.end());
        if (player->health <= 0) {
            PlaySound(sounds.loose);
            loadLevel();
        }

        if (enemiesRemaining <= 0)
            winTimer = fmin(winTimer + dt, 1);

        BeginDrawing();
        draw(camera);
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {0, 0, 0, (unsigned char)(winTimer * 48)});
        DrawText("Congrats!", (GetScreenWidth() - MeasureText("Congrats!", 60)) / 2, (GetScreenHeight() - 60) / 2, 60, ColorAlpha(RAYWHITE, winTimer));
        EndDrawing();
    }

    CloseWindow();

    return 0;
}

extern "C" void on_resize(int width, int height) {
    SetWindowSize(width, height);
}
