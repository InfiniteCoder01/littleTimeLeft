#pragma once
#include <raylib.h>
#include <raymath.h>
#include <vector>

struct Entity {
    Vector2 pos, size;
    Rectangle rect() const { return Rectangle { pos.x, pos.y, size.x, size.y }; };

    Entity(Vector2 pos, Vector2 size) : pos(pos), size(size) {}

    int collides() const;
    bool move(Vector2 delta);
};

struct Player : public Entity {
    Vector2 vel = {0, 0};
    Vector2 scarf[2];
    float health = 1.0;

    Player(Vector2 pos) : Entity(pos, {40, 40}) {}

    void update(float dt);
    void draw() const;
};


struct Bullet : public Entity {
    Vector2 vel = {0, 0};
    bool enemy;
    int health = 3;

    Bullet(Vector2 pos, Vector2 vel, bool enemy) : Entity(pos, {1, 1}), vel(vel), enemy(enemy) {}
    
    void update(float dt);
    void draw() const;
};
extern std::vector<Bullet> bullets;

struct Enemy : public Entity {
    float health = 1.0;
    float cooldown = 3.0;

    Enemy(Vector2 pos) : Entity(pos, {30, 30}) {}

    void update(float dt);
    void draw() const;
};
