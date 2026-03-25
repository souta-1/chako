#include "GameManager.h"
#include "globals.h"
#include "Input.h"
#include "DxLib.h"
#include <cstdlib>

inline bool CheckCollision(float x1, float y1, float w1, float h1,
    float x2, float y2, float w2, float h2)
{
    return !(x1 + w1 < x2 || x1 > x2 + w2 ||
        y1 + h1 < y2 || y1 > y2 + h2);
}

GameManager::GameManager()
{
    state = TITLE;
    selectedStage = 1;
    boss = nullptr;
    shakeTimer = 0;
    shakeX = 0;
    shakeY = 0;
}

GameManager::~GameManager()
{
    if (boss)
    {
        delete boss;
        boss = nullptr;
    }
}

void GameManager::ChangeState(GameState newState)
{
    state = newState;

    if (state == PLAY)
    {
        if (boss)
        {
            delete boss;
            boss = nullptr;
        }

        int hp = 30 + selectedStage * 10;
        boss = new Boss(WIN_WIDTH / 2 - 32, 50, selectedStage, hp);

        player.life = 3;
        player.x = WIN_WIDTH / 2;
        player.y = WIN_HEIGHT - 50;
        player.invincible = false;
        player.invincibleTime = 0;
    }
    else
    {
        if (boss)
        {
            delete boss;
            boss = nullptr;
        }
    }
}

void GameManager::Update()
{
    float dt = gDeltaTime;

    if (shakeTimer > 0)
    {
        shakeTimer -= dt;
        shakeX = (rand() % 7 - 3);
        shakeY = (rand() % 7 - 3);

        if (shakeTimer <= 0)
        {
            shakeX = 0;
            shakeY = 0;
        }
    }

    bool playerDead = false;

    switch (state)
    {
    case TITLE:
        if (Input::IsKeyDown(KEY_INPUT_RETURN))
            ChangeState(MENU);
        break;

    case MENU:
        if (Input::IsKeyDown(KEY_INPUT_UP))
        {
            selectedStage--;
            if (selectedStage < 1) selectedStage = maxStage;
        }

        if (Input::IsKeyDown(KEY_INPUT_DOWN))
        {
            selectedStage++;
            if (selectedStage > maxStage) selectedStage = 1;
        }

        if (Input::IsKeyDown(KEY_INPUT_RETURN))
            ChangeState(PLAY);
        break;

    case PLAY:

        player.Update(true);

        if (boss)
            boss->Update();

        if (boss)
        {
            for (auto& b : boss->bullets)
            {
                if (b.active && !player.invincible &&
                    CheckCollision(player.x, player.y,
                        player.width, player.height,
                        b.x - 5, b.y - 5, 10, 10))
                {
                    b.active = false;
                    player.TakeDamage();
                    shakeTimer = 0.3f;

                    if (player.life <= 0)
                        playerDead = true;

                    break;
                }
            }

            if (playerDead)
            {
                ChangeState(GAMEOVER);
                break;
            }

            for (auto& pb : player.bullets)
            {
                if (pb.active &&
                    CheckCollision(boss->x, boss->y,
                        boss->width, boss->height,
                        pb.x - 5, pb.y - 5, 10, 10))
                {
                    pb.active = false;
                    boss->currentHP--;

                    if (boss->currentHP <= 0)
                    {
                        ChangeState(CLEAR);
                        break;
                    }
                }
            }
        }
        break;

    case CLEAR:
    case GAMEOVER:
        if (Input::IsKeyDown(KEY_INPUT_RETURN))
            ChangeState(TITLE);
        break;
    }
}

void GameManager::Draw()
{
    // ★ まず背景を描画
    background.Draw(state);

    int offsetX = (int)shakeX;
    int offsetY = (int)shakeY;

    switch (state)
    {
    case TITLE:
        DrawFormatString(WIN_WIDTH / 2 - 120 + offsetX,
            WIN_HEIGHT / 2 - 40 + offsetY,
            GetColor(255, 255, 255),
            "ちゃこを倒せ");

        DrawFormatString(WIN_WIDTH / 2 - 150 + offsetX,
            WIN_HEIGHT / 2 + 10 + offsetY,
            GetColor(255, 255, 255),
            "Press Enter to Start");
        break;

    case MENU:
        DrawFormatString(WIN_WIDTH / 2 - 80 + offsetX,
            150 + offsetY,
            GetColor(255, 255, 255),
            "ステージ選択");

        for (int i = 1; i <= maxStage; i++)
        {
            int color = (i == selectedStage)
                ? GetColor(255, 255, 0)
                : GetColor(255, 255, 255);

            DrawFormatString(WIN_WIDTH / 2 - 60 + offsetX,
                200 + i * 40 + offsetY,
                color,
                "ステージ %d", i);
        }
        break;

    case PLAY:

        player.Draw();

        if (boss)
            boss->Draw();

        for (int i = 0; i < player.life; i++)
        {
            DrawBox(20 + i * 25, 20,
                40 + i * 25, 40,
                GetColor(0, 255, 0), TRUE);
        }

        if (boss)
        {
            float hpRate = (float)boss->currentHP / boss->maxHP;

            DrawBox(200, 20,
                200 + (int)(hpRate * 400), 40,
                GetColor(255, 0, 0), TRUE);

            DrawBox(200 + (int)(hpRate * 400), 20,
                600, 40,
                GetColor(100, 100, 100), TRUE);
        }
        break;

    case CLEAR:
        DrawFormatString(WIN_WIDTH / 2 - 100 + offsetX,
            WIN_HEIGHT / 2 - 20 + offsetY,
            GetColor(0, 255, 0),
            "ステージクリア！");
        break;

    case GAMEOVER:
        DrawFormatString(WIN_WIDTH / 2 - 100 + offsetX,
            WIN_HEIGHT / 2 - 20 + offsetY,
            GetColor(255, 0, 0),
            "ゲームオーバー");
        break;
    }
}