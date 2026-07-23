#include <raylib.h>
#include "level.h"

Image level;
Texture2D levelTexture;
Player player({});
std::vector<Enemy> enemies;
float timer;

Vector2 mouse;

void loadLevel() {
    level = LoadImage("assets/level.png");
    levelTexture = LoadTextureFromImage(level);
    player = Player({100, 100});
    enemies = {
        Enemy({300, 300}),
        Enemy({400, 300}),
    };
    bullets.clear();
    timer = 10.0;
}
