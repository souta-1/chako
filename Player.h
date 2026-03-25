#pragma once
#include <vector>

class Player {
public:
    struct Bullet {
        float x, y;
        float speed;
        bool active;
    };

    Player();
    void Update(bool canShoot);
    void Draw();
    void TakeDamage();

    float x, y, width, height;
    float speed;
    int life;
    bool invincible;
    float invincibleTime;
    int shotNum;
    std::vector<Bullet> bullets;
};