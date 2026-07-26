#include <raylib.h>
#include <string.h>
#include "level.h"
#include "entity/entity.h"

const Vector2 TILE_SIZE = {200, 200};
const Vector2 LEVEL_SIZE = {20, 20};
const char *level =
    "####################"
    "#G2#W4#R  E#3 #  E #"
    "#  #e #e  2#E   3e #"
    "##e# ## ######## # #"
    "#3         3     # #"
    "################## #"
    "############X###  e#"
    "#4      e  e 4##eG #"
    "#3  ## e      ### ##"
    "#2 e##    2 e ##  e#"
    "##  ##  3R E  ##e 3#"
    "##e ##e 2 e e ### ##"
    "## ###  e 4   ##2 e#"
    "## R # E3 3   ##3 E#"
    "#  ###We4   4 #### #"
    "#  #4############# #"
    "#   E #  e      2 4#"
    "#gE   # Ee #  ###  #"
    "#W e     e #EW #Re #"
    "####################";

float timer;
int enemiesRemaining;
std::vector<std::unique_ptr<Object>> objects;
std::vector<std::unique_ptr<Object>> objectQueue;
Player *player;

Vector2 mouse;

void loadLevel() {
    objects.clear();
    player = new Player({300, 500});
    objects.emplace_back(player);
    for (int y = 0; y < LEVEL_SIZE.y; y++) {
        for (int x = 0; x < LEVEL_SIZE.x; x++) {
            const auto tile = getTile(x, y);
            auto pos = Vector2 {x + 0.6f, y + 0.6f} * TILE_SIZE;
            if (strchr("WRG", tile)) pos += Vector2 {0.2, 0.3} * TILE_SIZE;
            if (tile == '2')
                objects.emplace_back(new Visual(pos, Visual::vTires2));
            else if (tile == '3')
                objects.emplace_back(new Visual(pos, Visual::vTires3));
            else if (tile == '4')
                objects.emplace_back(new Visual(pos, Visual::vTires4));
            else if (tile == 'g')
                objects.emplace_back(new Visual(pos, Visual::vGoblin));
            else if (tile == 'W')
                objects.emplace_back(new Visual(pos, Visual::vCarW));
            else if (tile == 'R')
                objects.emplace_back(new Visual(pos, Visual::vCarR));
            else if (tile == 'G')
                objects.emplace_back(new Visual(pos, Visual::vCarG));
            else if (tile == 'e')
                objects.emplace_back(new Enemy(pos, Enemy::eCube));
            else if (tile == 'E')
                objects.emplace_back(new Enemy(pos, Enemy::eBall));
        }
    }
    timer = 10.0;
}

char getTile(int x, int y) {
    if (x < 0 || x >= LEVEL_SIZE.x || y < 0 || y >= LEVEL_SIZE.y) return ' ';
    return level[x + y * (int)LEVEL_SIZE.x];
}

char getTile(Vector2 pixel) {
    const auto pos = pixel / TILE_SIZE;
    return getTile(floor(pos.x), floor(pos.y));
}

void drawLevel(const Camera2D &camera) {
    const auto tl = GetScreenToWorld2D({0, 0}, camera);
    const auto br = GetScreenToWorld2D({(float)GetScreenWidth(), (float)GetScreenHeight()}, camera);
    { // Background
        const Vector2 bgsz = {(float)textures.background.width, (float)textures.background.height};
        const auto tlbg = tl / bgsz, brbg = br / bgsz;
        for (int y = floor(tlbg.y); y < ceil(brbg.y); y++) {
            for (int x = floor(tlbg.x); x < ceil(brbg.x); x++) {
                DrawTexture(textures.background, x * bgsz.x, y * bgsz.y, WHITE);
            }
        }
    }

    const auto tlti = tl / TILE_SIZE, brti = br / TILE_SIZE;
    for (int y = floor(tlti.y); y < ceil(brti.y); y++) {
        for (int x = floor(tlti.x); x < ceil(brti.x); x++) {
            const auto tile = getTile(x, y);
            const auto drawTile = [x, y] (int tx, int ty) {
                DrawTexturePro(
                    textures.tiles,
                    {tx * 768.f, ty * 768.f, 768, 768},
                    {floor(x * TILE_SIZE.x), floor(y * TILE_SIZE.y), TILE_SIZE.x + 0.5f, TILE_SIZE.y + 0.5f},
                    {0, 0},
                    0.0,
                    WHITE
                );
            };
            if (tile == '#') drawTile(0, !strchr("#X", getTile(x, y + 1)));
            else if (tile == 'X') drawTile(1, 1);
        }
    }
}
