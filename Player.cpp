#include "Player.h"
#include "DxLib.h"
#include "globals.h"

Player::Player()
{
    x = WIN_WIDTH / 2;
    y = WIN_HEIGHT - 80;

    width = 48;
    height = 48;

    life = 3;

    invincible = false;
    invincibleTime = 0;

    imageHandle = LoadGraph("Assets/Player.png");
}

Player::~Player()
{
    DeleteGraph(imageHandle);
}

void Player::Update(bool canShoot)
{
    float speed = 5.0f;

    if (CheckHitKey(KEY_INPUT_LEFT))  x -= speed;
    if (CheckHitKey(KEY_INPUT_RIGHT)) x += speed;
    if (CheckHitKey(KEY_INPUT_UP))    y -= speed;
    if (CheckHitKey(KEY_INPUT_DOWN))  y += speed;

    // âÊñ ì‡êßå¿
    if (x < 0) x = 0;
    if (x + width > WIN_WIDTH) x = WIN_WIDTH - width;
    if (y < 0) y = 0;
    if (y + height > WIN_HEIGHT) y = WIN_HEIGHT - height;

    // ==========================
    // íeî≠éÀÅiä‘äuÇçLÇ∞ÇΩî≈Åj
    // ==========================

    static int shotTimer = 0;   // Å© ÉçÅ[ÉJÉãstaticÇ»ÇÃÇ≈íËã`í«â¡Ç»Çµ
    shotTimer++;

    if (canShoot && CheckHitKey(KEY_INPUT_Z) && shotTimer >= 15)
    {
        shotTimer = 0;

        Bullet b;
        b.x = x + width / 2;
        b.y = y;
        b.speed = -8.0f;
        b.active = true;
        bullets.push_back(b);
    }

    // íeà⁄ìÆ
    for (auto& b : bullets)
    {
        if (!b.active) continue;

        b.y += b.speed;

        if (b.y < 0)
            b.active = false;
    }

    // ñ≥ìGéûä‘
    if (invincible)
    {
        invincibleTime -= gDeltaTime;
        if (invincibleTime <= 0)
        {
            invincible = false;
        }
    }
}

void Player::Draw()
{
    if (invincible)
    {
        if ((int)(invincibleTime * 10) % 2 == 0)
            DrawGraph((int)x, (int)y, imageHandle, TRUE);
    }
    else
    {
        DrawGraph((int)x, (int)y, imageHandle, TRUE);
    }

    // ÉvÉåÉCÉÑÅ[íe
    for (auto& b : bullets)
    {
        if (b.active)
        {
            DrawCircle((int)b.x, (int)b.y, 4,
                GetColor(0, 255, 255), TRUE);
        }
    }
}

void Player::TakeDamage()
{
    if (invincible) return;

    life--;
    invincible = true;
    invincibleTime = 1.5f;
}