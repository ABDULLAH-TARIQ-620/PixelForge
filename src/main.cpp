// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include <raylib.h>

#include "app.h"

using namespace std;

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 700;
const int MIN_WINDOW_WIDTH = 960;
const int MIN_WINDOW_HEIGHT = 640;
const int TARGET_FPS = 60;

// Opens the PixelForge window and runs the app loop until closed.
int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PixelForge");
    SetWindowMinSize(MIN_WINDOW_WIDTH, MIN_WINDOW_HEIGHT);
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);
    ChangeDirectory(GetApplicationDirectory());

    App app;

    while (!app.shouldQuit())
    {
        app.frame();
    }

    app.unload();
    CloseWindow();
    return 0;
}
