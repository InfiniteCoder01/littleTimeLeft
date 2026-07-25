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
        Enemy({500, 300}, Enemy::eCube),
        Enemy({600, 300}, Enemy::eCube),
        Enemy({800, 100}, Enemy::eBall),
    };
    bullets.clear();
    timer = 10.0;
}
