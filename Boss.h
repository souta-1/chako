#pragma once
#include <vector>

struct BossBullet
{
    float x, y;
    float speedX, speedY;
    bool active;
};

class Boss
{
public:
    float x, y;
    float width, height;

    int level;
    int maxHP;
    int currentHP;

    float moveDir;

    int imageHandle;

    std::vector<BossBullet> bullets;

    Boss(float _x, float _y, int _level, int _hp);
    ~Boss();

    void Update();
    void Draw();

private:
    int shotTimer;   // ★ 発射タイマー
};