#pragma once
#include "GameState.h"
#include "Player.h"
#include "Boss.h"
#include "Background.h"

class GameManager
{
public:
    GameManager();
    ~GameManager();

    void Update();
    void Draw();
    void ChangeState(GameState newState);

private:
    GameState state;

    Player player;
    Boss* boss;

    Background background;   // š ”wŒiƒƒ“ƒo

    int selectedStage = 1;
    const int maxStage = 3;

    float shakeTimer;
    float shakeX;
    float shakeY;
};