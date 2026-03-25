#include "DxLib.h"
#include "globals.h"
#include "Input.h"
#include "GameManager.h"

int crrTime, prevTime;

void DxInit() {
    ChangeWindowMode(TRUE);
    SetWindowSizeChangeEnableFlag(FALSE, FALSE);
    SetMainWindowText("íeñãÉQÅ[ÉÄ");
    SetGraphMode(WIN_WIDTH, WIN_HEIGHT, 32);
    if (DxLib_Init() == -1) DxLib_End();
    SetDrawScreen(DX_SCREEN_BACK);
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    DxInit();
    GameManager game;
    crrTime = GetNowCount();
    prevTime = GetNowCount();

    while (true) {
        ClearDrawScreen();
        Input::KeyStateUpdate();

        crrTime = GetNowCount();
        gDeltaTime = (crrTime - prevTime) / 1000.0f;

        game.Update();
        game.Draw();

        ScreenFlip();
        WaitTimer(16);
        prevTime = crrTime;

        if (ProcessMessage() == -1) break;
        if (Input::IsKeyDown(KEY_INPUT_ESCAPE)) break;
    }

    DxLib_End();
    return 0;
}