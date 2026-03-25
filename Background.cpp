#include "Background.h"
#include "GameManager.h"   // Å© Ç±Ç±Ç≈ñ{ëÃÇì«Çﬁ

Background::Background()
{
    titleHandle = LoadGraph("Assets/bg_title.png");
    menuHandle = LoadGraph("Assets/bg_menu.png");
    playHandle = LoadGraph("Assets/bg_play.png");
    clearHandle = LoadGraph("Assets/bg_clear.png");
    gameoverHandle = LoadGraph("Assets/bg_gameover.png");
}

Background::~Background()
{
    if (titleHandle != -1)    DeleteGraph(titleHandle);
    if (menuHandle != -1)     DeleteGraph(menuHandle);
    if (playHandle != -1)     DeleteGraph(playHandle);
    if (clearHandle != -1)    DeleteGraph(clearHandle);
    if (gameoverHandle != -1) DeleteGraph(gameoverHandle);
}

void Background::Draw(GameState state)
{
    switch (state)
    {
    case GameState::TITLE:
        if (titleHandle != -1) DrawGraph(0, 0, titleHandle, TRUE);
        break;

    case GameState::MENU:
        if (menuHandle != -1) DrawGraph(0, 0, menuHandle, TRUE);
        break;

    case GameState::PLAY:
        if (playHandle != -1) DrawGraph(0, 0, playHandle, TRUE);
        break;

    case GameState::CLEAR:
        if (clearHandle != -1) DrawGraph(0, 0, clearHandle, TRUE);
        break;

    case GameState::GAMEOVER:
        if (gameoverHandle != -1) DrawGraph(0, 0, gameoverHandle, TRUE);
        break;
    }
}