#include "Boss.h"
#include "DxLib.h"
#include "globals.h"
#include <cmath>

Boss::Boss(float _x, float _y, int _level, int _hp)
{
    x = _x;
    y = _y;
    width = 64;
    height = 64;

    level = _level;
    maxHP = _hp;
    currentHP = _hp;

    moveDir = 1.0f;
    shotTimer = 0;

    if (level == 1)
        imageHandle = LoadGraph("Assets/Boss1.png");
    else if (level == 2)
        imageHandle = LoadGraph("Assets/Boss2.png");
    else
        imageHandle = LoadGraph("Assets/Boss3.png");
}

Boss::~Boss()
{
    DeleteGraph(imageHandle);
}

void Boss::Update()
{
    // =========================
    // 横移動
    // =========================
    x += 3.0f * moveDir;

    if (x <= 0)
    {
        x = 0;
        moveDir = 1.0f;
    }

    if (x + width >= WIN_WIDTH)
    {
        x = WIN_WIDTH - width;
        moveDir = -1.0f;
    }

    // =========================
    // 第二形態判定（HP半分以下）
    // =========================
    bool secondPhase = (currentHP <= maxHP / 2);

    shotTimer++;

    int interval;
    int bulletCount;
    float speed;

    if (level == 1)
    {
        interval = 60;
        bulletCount = 6;
        speed = 3.0f;
    }
    else if (level == 2)
    {
        if (!secondPhase)
        {
            // 第一形態（やさしめ）
            interval = 55;
            bulletCount = 8;
            speed = 3.5f;
        }
        else
        {
            // 第二形態（今の強さ）
            interval = 35;
            bulletCount = 12;
            speed = 4.5f;
        }
    }
    else // level 3
    {
        if (!secondPhase)
        {
            // 第一形態（少し抑えめ）
            interval = 40;
            bulletCount = 12;
            speed = 4.5f;
        }
        else
        {
            // 第二形態（今の強さ）
            interval = 20;
            bulletCount = 18;
            speed = 6.0f;
        }
    }

    if (shotTimer >= interval)
    {
        shotTimer = 0;

        for (int i = 0; i < bulletCount; i++)
        {
            float angle = (6.28f / bulletCount) * i;

            BossBullet b;
            b.x = x + width / 2;
            b.y = y + height / 2;
            b.speedX = cosf(angle) * speed;
            b.speedY = sinf(angle) * speed;
            b.active = true;

            bullets.push_back(b);
        }
    }

    // =========================
    // 弾移動
    // =========================
    for (auto& b : bullets)
    {
        if (!b.active) continue;

        b.x += b.speedX;
        b.y += b.speedY;

        if (b.x < -50 || b.x > WIN_WIDTH + 50 ||
            b.y < -50 || b.y > WIN_HEIGHT + 50)
        {
            b.active = false;
        }
    }
}

void Boss::Draw()
{
    DrawGraph((int)x, (int)y, imageHandle, TRUE);

    for (auto& b : bullets)
    {
        if (b.active)
        {
            DrawCircle((int)b.x, (int)b.y, 6,
                GetColor(255, 255, 0), TRUE);
        }
    }
}