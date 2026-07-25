#pragma once
#include "raylib.h"
#include <raylib.h>
#include <raymath.h>
#include <vector>

extern struct Textures {
    Texture2D player;
    Texture2D scarf;

    // Bullets
    Texture2D bGreen;
    Texture2D bRed;
    Texture2D bSpike;

    // Enemies
    Texture2D enemyCube;
    Texture2D enemyBall;

    // Shadows
    Texture2D shadowEllipse;
} textures;

struct Entity {
    Vector2 pos, size, vel = {0, 0};
    Rectangle rect() const { return Rectangle { pos.x, pos.y, size.x, size.y }; };
    Vector2 center() const { return pos + size / 2; }

    Entity(Vector2 pos, Vector2 size) : pos(pos), size(size) {}

    int collides() const;
    bool move(Vector2 delta);
    bool moveAccelerate(Vector2 targetVelocity, float dt);
    void shoot(Vector2 dir, Vector2 vel, int type) const;

    void pushWiggle(float scale, float angle) const;
    void pushWiggleFromVel() const;
    void drawSpriteCentered(Texture tex, bool flip, Color tint, float centerScale = 1) const;
    void drawBulletOffset(Vector2 dir, float alpha, bool enemy) const;
};

struct Player : public Entity {
    Vector2 scarf[2];
    float health = 1.0;
    float cooldown = 0.0;

    Player(Vector2 pos) : Entity(pos, {120, 120}) {}

    void update(float dt);
    void draw() const;
};


struct Bullet : public Entity {
    static const int width = 30;

    enum Type {
        bGreen,
        bRed,
        bSpike,
    } type;
    float angle;
    int health = 3;

    Bullet(Vector2 pos, Vector2 vel, float angle, Type type) : Entity(pos, {width, width}), angle(angle), type(type) {
        this->vel = vel;
    }
    
    void update(float dt);
    void draw() const;
};
extern std::vector<Bullet> bullets;

struct Enemy : public Entity {
    enum Type {
        eCube,
        eBall,
    } type;
    float cooldown;
    float health, maxHealth;
    
    Enemy(Vector2 pos, Type type) : Entity(pos, type == eBall ? Vector2{300, 300} : Vector2{80, 80}), type(type) {
        cooldown = GetRandomValue(0, 5) / 10.0;
        if (type == eBall) maxHealth = 3.0;
        else maxHealth = 1.0;
        health = maxHealth;
    }

    void update(float dt);
    void draw() const;
    void drawShadow() const;
};
