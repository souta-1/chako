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

    // レベルごとに画像読み込み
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
    // 弾発射ロジック（難易度分離）
    // =========================
    shotTimer++;

    int interval;
    int bulletCount;
    float speed;

    if (level == 1)
    {
        interval = 60;       // 遅い
        bulletCount = 6;     // 少ない
        speed = 3.0f;        // 遅い
    }
    else if (level == 2)
    {
        interval = 35;
        bulletCount = 12;
        speed = 4.5f;
    }
    else // level 3
    {
        interval = 20;       // 速い
        bulletCount = 18;    // 多い
        speed = 6.0f;        // 速い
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
    // ボス画像
    DrawGraph((int)x, (int)y, imageHandle, TRUE);

    // 弾（黄色）
    for (auto& b : bullets)
    {
        if (b.active)
        {
            DrawCircle((int)b.x, (int)b.y, 6,
                GetColor(255, 255, 0), TRUE);
        }
    }
}