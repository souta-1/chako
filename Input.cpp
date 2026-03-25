#include "Input.h"
#include <DxLib.h>
#include <cstring>

namespace Input {
    const int KEY_MAX = 255;
    char keyBuff[KEY_MAX];
    char keyBuffOld[KEY_MAX];
    char key_down[KEY_MAX];
    char key_up[KEY_MAX];
    char Key_Keep[KEY_MAX];

    void KeyStateUpdate() {
        memcpy(keyBuffOld, keyBuff, sizeof(char) * KEY_MAX);
        GetHitKeyStateAll(keyBuff);
        for (int i = 0;i < KEY_MAX;i++) {
            if (keyBuff[i] && keyBuffOld[i]) Key_Keep[i]++;
            int key_xor = keyBuff[i] ^ keyBuffOld[i];
            if (key_xor) Key_Keep[i] = 0;
            key_down[i] = key_xor & keyBuff[i];
            key_up[i] = key_xor & keyBuffOld[i];
        }
    }

    bool IsKeyUP(int keyCode) { return key_up[keyCode]; }
    bool IsKeyDown(int keyCode) { return key_down[keyCode]; }
    int IsKeepKeyDown(int keyCode) { return Key_Keep[keyCode]; }
}