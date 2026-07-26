#pragma once
#include "raylib.h"
#include <raylib.h>
#include <raymath.h>

extern struct Textures {
    Texture2D background;
    Texture2D tiles;
    Texture2D player;
    Texture2D happy;
    Texture2D scarf;

    // Bullets
    Texture2D bGreen;
    Texture2D bRed;
    Texture2D bSpike;

    // Enemies
    Texture2D enemyCube;
    Texture2D enemyBall;
    
    // Visuals
    Texture2D visTires2;
    Texture2D visTires3;
    Texture2D visTires4;
    Texture2D visGoblin;
    Texture2D visCarW;
    Texture2D visCarR;
    Texture2D visCarG;

    // Shadows
    Texture2D shadowEllipse;
    Texture2D shadowTires2;
    Texture2D shadowTires3;
    Texture2D shadowTires4;
    Texture2D shadowCar;

    // Title screen
    Texture2D titleScreen;
    Texture2D buttonPlayRed;
    Texture2D buttonPlayYellow;
    Texture2D buttonAuthors;
    Texture2D buttonSkin;
} textures;

extern struct Sounds {
    Sound click;
    Sound hurt;
    Sound playerHurt;
    Sound boom;
    Sound loose;

    void adjustSpeed(float speed) {
        SetSoundPitch(click, speed);
        SetSoundPitch(hurt, speed);
        SetSoundPitch(playerHurt, speed);
        SetSoundPitch(boom, speed);
        SetSoundPitch(loose, speed);
    }
} sounds;

struct Bullet;
struct Object {
    Vector2 pos;
    float health = 1;

    virtual ~Object() {}

    virtual Rectangle hitbox() const { return {pos.x, pos.y, 1, 1}; }
    virtual bool collideable() const { return false; }

    virtual void onBulletHit(Bullet &bullet) {}
    virtual void onDeath() {}
    virtual void update(float dt) {}
    virtual void draw() const = 0;
    virtual void drawShadow() const {}

    inline void kill() { health = -1; }
};

struct Visual : public Object {
    enum Type {
        vTires2,
        vTires3,
        vTires4,
        vGoblin,
        vCarW,
        vCarR,
        vCarG,
    };

    const float scale = 0.2;
    Type type;

    Visual(Vector2 pos, Type type) : type(type) {
        this->pos = pos;
    }

    Texture2D texture() const;
    Rectangle hitbox() const override {
        auto w = texture().width * scale * 0.8f, h = 80.f;
        return {pos.x - w / 2, pos.y - h, w, h };
    }

    bool collideable() const override { return true; }

    void draw() const override;
    void drawShadow() const override;
};

struct Entity : public Object {
    Vector2 size, vel = {0, 0};
    Vector2 center() const { return pos - Vector2{0, size.y / 2}; }
    Rectangle hitbox() const override {
        return Rectangle { pos.x - size.x / 2, pos.y - size.y, size.x, size.y };
    }

    Entity(Vector2 pos, Vector2 size) : size(size) {
        this->pos = pos;
    }

    bool collides() const;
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
    float cooldown = 0.0;

    Player(Vector2 pos) : Entity(pos, {120, 120}) {
        scarf[0] = scarf[1] = pos;
    }

    Rectangle hitbox() const override {
        return Rectangle { pos.x - size.x  * 0.3f, pos.y - size.y, size.x * 0.6f, size.y };
    }

    void onBulletHit(Bullet &bullet) override;
    void update(float dt) override;
    void draw() const override;
};


struct Bullet : public Entity {
    static const int width = 45;

    enum Type {
        bGreen,
        bRed,
        bSpike,
    } type;
    float angle;

    Bullet(Vector2 pos, Vector2 vel, float angle, Type type) : Entity(pos + Vector2 {0, width / 2.f}, {width, width}), angle(angle), type(type) {
        this->vel = vel;
        health = 3;
    }
    
    void onBulletHit(Bullet &bullet) override;
    void update(float dt) override;
    void draw() const override;
};

struct Enemy : public Entity {
    enum Type {
        eCube,
        eBall,
    } type;
    float cooldown;
    float maxHealth;
    
    Enemy(Vector2 pos, Type type) : Entity(pos, type == eBall ? Vector2{300, 300} : Vector2{80, 80}), type(type) {
        cooldown = GetRandomValue(0, 5) / 10.0;
        if (type == eBall) maxHealth = 3.0;
        else maxHealth = 1.0;
        health = maxHealth;
    }

    void onBulletHit(Bullet &bullet) override;
    void onDeath() override;
    void update(float dt) override;
    void draw() const override;
    void drawShadow() const override;
};
