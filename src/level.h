#pragma once
#include <raylib.h>
#include <raymath.h>
#include <vector>
#include <memory>
#include "entity/entity.h"

extern float timer;
extern int enemiesRemaining;
extern std::vector<std::unique_ptr<Object>> objects;
extern std::vector<std::unique_ptr<Object>> objectQueue;
extern Player *player;

extern Vector2 mouse;

void loadLevel();
char getTile(int x, int y);
char getTile(Vector2 pixel);
void drawLevel(const Camera2D &camera);
