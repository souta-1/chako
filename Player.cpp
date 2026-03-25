#include "Player.h"
#include "globals.h"
#include "Input.h"
#include "DxLib.h"

Player::Player() {
    x = WIN_WIDTH / 2;
    y = WIN_HEIGHT - 50;
    width = 32;
    height = 32;
    speed = 300.0f;
    life = 3;
    invincible = false;
    invincibleTime = 0;
    shotNum = 1;
}

void Player::Update(bool canShoot) {
    float dt = gDeltaTime;

    // 横移動（押しっぱなし）
    if (Input::IsKeepKeyDown(KEY_INPUT_LEFT)) x -= speed * dt;
    if (Input::IsKeepKeyDown(KEY_INPUT_RIGHT)) x += speed * dt;

    if (x < 0) x = 0;
    if (x + width > WIN_WIDTH) x = WIN_WIDTH - width;

    // 弾更新
    for (auto& b : bullets) {
        if (!b.active) continue;
        b.y -= b.speed * dt;
        if (b.y < 0) b.active = false;
    }

    // 弾発射（押しっぱなし連射）
    static float shotTimer = 0;
    shotTimer -= dt;
    if (canShoot && Input::IsKeepKeyDown(KEY_INPUT_Z) && shotTimer <= 0) {
        for (int i = 0;i < shotNum;i++) {
            Bullet b;
            b.x = x + width / 2 - 5 + (i - (shotNum - 1) / 2) * 10;
            b.y = y;
            b.active = true;
            b.speed = 400.0f;
            bullets.push_back(b);
        }
        shotTimer = 0.2f;
    }

    // 無敵
    if (invincible) {
        invincibleTime -= dt;
        if (invincibleTime <= 0) invincible = false;
    }
}

void Player::Draw() {
    int color = invincible ? GetColor(255, 255, 255) : GetColor(0, 0, 255);
    DrawBox((int)x, (int)y, (int)(x + width), (int)(y + height), color, TRUE);

    for (auto& b : bullets) {
        if (b.active)
            DrawBox((int)b.x, (int)b.y, (int)(b.x + 10), (int)(b.y + 10), GetColor(0, 255, 255), TRUE);
    }
}

void Player::TakeDamage() {
    if (!invincible) {
        life--;
        invincible = true;
        invincibleTime = 1.0f;
    }
}