#include <raylib.h>

#include "canvas.h"

using namespace std;

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 700;
const int MIN_WINDOW_WIDTH = 960;
const int MIN_WINDOW_HEIGHT = 640;
const int TARGET_FPS = 60;

const int TEST_CANVAS_SIZE = 16;
const int PREVIEW_ZOOM = 24;
const int CHECKER_SIZE = 16;

const Color BACKGROUND_COLOR = { 30, 30, 36, 255 };
const Color CHECKER_LIGHT = { 215, 215, 220, 255 };
const Color CHECKER_DARK = { 175, 175, 182, 255 };
const Color BORDER_COLOR = { 90, 90, 105, 255 };

// Paints a few sample pixels to verify sharpness and transparency.
void paintTestPixels(Canvas& canvas)
{
    const Color red = { 220, 60, 60, 255 };
    const Color green = { 60, 190, 90, 255 };
    const Color blue = { 65, 130, 235, 255 };
    const Color halfYellow = { 245, 210, 50, 140 };

    canvas.setPixel(3, 3, red);
    canvas.setPixel(4, 3, red);
    canvas.setPixel(5, 3, red);
    canvas.setPixel(4, 2, red);
    canvas.setPixel(4, 4, red);

    canvas.setPixel(10, 4, green);
    canvas.setPixel(11, 4, green);
    canvas.setPixel(10, 5, green);
    canvas.setPixel(11, 5, green);

    canvas.setPixel(2, 11, blue);
    canvas.setPixel(3, 12, blue);
    canvas.setPixel(4, 13, blue);

    canvas.setPixel(8, 10, halfYellow);
    canvas.setPixel(9, 10, halfYellow);
}

// Draws a checkerboard behind the canvas so transparent pixels are visible.
void drawCheckerboard(int originX, int originY, int areaWidth, int areaHeight)
{
    int rows = (areaHeight + CHECKER_SIZE - 1) / CHECKER_SIZE;
    int columns = (areaWidth + CHECKER_SIZE - 1) / CHECKER_SIZE;

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < columns; col++)
        {
            int drawX = originX + col * CHECKER_SIZE;
            int drawY = originY + row * CHECKER_SIZE;
            int squareWidth = CHECKER_SIZE;
            int squareHeight = CHECKER_SIZE;

            if (drawX + squareWidth > originX + areaWidth)
            {
                squareWidth = (originX + areaWidth) - drawX;
            }

            if (drawY + squareHeight > originY + areaHeight)
            {
                squareHeight = (originY + areaHeight) - drawY;
            }

            Color squareColor = CHECKER_DARK;

            if ((row + col) % 2 == 0)
            {
                squareColor = CHECKER_LIGHT;
            }

            DrawRectangle(drawX, drawY, squareWidth, squareHeight, squareColor);
        }
    }
}

// Opens the PixelForge window and displays a test Canvas over a checkerboard.
int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PixelForge");
    SetWindowMinSize(MIN_WINDOW_WIDTH, MIN_WINDOW_HEIGHT);
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);

    Canvas canvas(TEST_CANVAS_SIZE, TEST_CANVAS_SIZE);
    paintTestPixels(canvas);

    Image blankImage = GenImageColor(canvas.getWidth(), canvas.getHeight(), BLANK);
    Texture2D canvasTexture = LoadTextureFromImage(blankImage);
    UnloadImage(blankImage);
    SetTextureFilter(canvasTexture, TEXTURE_FILTER_POINT);

    while (!WindowShouldClose())
    {
        int canvasScreenWidth = canvas.getWidth() * PREVIEW_ZOOM;
        int canvasScreenHeight = canvas.getHeight() * PREVIEW_ZOOM;
        int originX = (GetScreenWidth() - canvasScreenWidth) / 2;
        int originY = (GetScreenHeight() - canvasScreenHeight) / 2;
        Vector2 origin = { static_cast<float>(originX), static_cast<float>(originY) };

        UpdateTexture(canvasTexture, canvas.getPixels().data());

        BeginDrawing();
        ClearBackground(BACKGROUND_COLOR);
        drawCheckerboard(originX, originY, canvasScreenWidth, canvasScreenHeight);
        DrawTextureEx(canvasTexture, origin, 0.0f, static_cast<float>(PREVIEW_ZOOM), WHITE);
        DrawRectangleLines(originX - 1, originY - 1, canvasScreenWidth + 2, canvasScreenHeight + 2, BORDER_COLOR);
        EndDrawing();
    }

    UnloadTexture(canvasTexture);
    CloseWindow();
    return 0;
}
