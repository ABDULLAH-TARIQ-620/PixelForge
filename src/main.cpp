#include <raylib.h>

using namespace std;

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 700;
const int MIN_WINDOW_WIDTH = 960;
const int MIN_WINDOW_HEIGHT = 640;
const int TARGET_FPS = 60;
const Color BACKGROUND_COLOR = { 30, 30, 36, 255 };

// Opens the PixelForge window and runs the loop until the user closes it.
int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PixelForge");
    SetWindowMinSize(MIN_WINDOW_WIDTH, MIN_WINDOW_HEIGHT);
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BACKGROUND_COLOR);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
