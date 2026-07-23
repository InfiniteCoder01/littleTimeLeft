#pragma once
#include <raylib.h>
#include <raymath.h>
#include <vector>
#include "entity/entity.h"

extern Image level;
extern Texture2D levelTexture;
extern Player player;
extern std::vector<Enemy> enemies;
extern float timer;

extern Vector2 mouse;

void loadLevel();
