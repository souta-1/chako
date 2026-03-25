#pragma once
#include "DxLib.h"
#include "GameState.h"

class Background
{
public:
    Background();
    ~Background();

    void Draw(GameState state);

private:
    int titleHandle;
    int menuHandle;
    int playHandle;
    int clearHandle;
    int gameoverHandle;
};