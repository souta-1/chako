#pragma once

namespace Input {
    void KeyStateUpdate();
    bool IsKeyUP(int keyCode);
    bool IsKeyDown(int keyCode);
    int IsKeepKeyDown(int keyCode);
}