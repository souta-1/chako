#pragma once
#include <vector>

struct Bullet
{
    float x, y;
    float speed;
    bool active;
};

class Player
{
public:
    float x, y;
    float width, height;

    int life;

    bool invincible;
    float invincibleTime;

    int imageHandle;   // Åöí«â¡

    std::vector<Bullet> bullets;

    Player();
    ~Player();

    void Update(bool canShoot);
    void Draw();
    void TakeDamage();
};