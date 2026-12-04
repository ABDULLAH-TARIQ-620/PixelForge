#include <cmath>
#include <raylib.h>

#include "canvas.h"
#include "tools.h"

using namespace std;

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 700;
const int MIN_WINDOW_WIDTH = 960;
const int MIN_WINDOW_HEIGHT = 640;
const int TARGET_FPS = 60;

const int INITIAL_CANVAS_SIZE = 32;
const int PREVIEW_ZOOM = 16;
const int CHECKER_SIZE = 16;
const int DEFAULT_BRUSH_SIZE = 1;

const Color BACKGROUND_COLOR = { 30, 30, 36, 255 };
const Color CHECKER_LIGHT = { 215, 215, 220, 255 };
const Color CHECKER_DARK = { 175, 175, 182, 255 };
const Color BORDER_COLOR = { 90, 90, 105, 255 };
const Color PENCIL_COLOR = { 230, 65, 65, 255 };

// Converts a window mouse position into a canvas pixel and reports if it is inside.
bool screenToCanvas(Vector2 screenPosition, Vector2 canvasOrigin, float zoom, const Canvas& canvas, Point& pixel)
{
    float localX = (screenPosition.x - canvasOrigin.x) / zoom;
    float localY = (screenPosition.y - canvasOrigin.y) / zoom;

    pixel.x = static_cast<int>(floor(localX));
    pixel.y = static_cast<int>(floor(localY));

    return canvas.isInside(pixel.x, pixel.y);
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

// Opens the PixelForge window and lets the user paint with the pencil tool.
int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PixelForge");
    SetWindowMinSize(MIN_WINDOW_WIDTH, MIN_WINDOW_HEIGHT);
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);

    Canvas canvas(INITIAL_CANVAS_SIZE, INITIAL_CANVAS_SIZE);

    Image blankImage = GenImageColor(canvas.getWidth(), canvas.getHeight(), BLANK);
    Texture2D canvasTexture = LoadTextureFromImage(blankImage);
    UnloadImage(blankImage);
    SetTextureFilter(canvasTexture, TEXTURE_FILTER_POINT);

    bool isDrawing = false;
    Point previousPixel = { 0, 0 };

    while (!WindowShouldClose())
    {
        int canvasScreenWidth = canvas.getWidth() * PREVIEW_ZOOM;
        int canvasScreenHeight = canvas.getHeight() * PREVIEW_ZOOM;
        int originX = (GetScreenWidth() - canvasScreenWidth) / 2;
        int originY = (GetScreenHeight() - canvasScreenHeight) / 2;
        Vector2 origin = { static_cast<float>(originX), static_cast<float>(originY) };

        Point mousePixel = { 0, 0 };
        bool isInside = screenToCanvas(GetMousePosition(), origin, static_cast<float>(PREVIEW_ZOOM), canvas, mousePixel);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isInside)
        {
            isDrawing = true;
            drawPencil(canvas, mousePixel, PENCIL_COLOR, DEFAULT_BRUSH_SIZE);
            previousPixel = mousePixel;
        }
        else if (isDrawing)
        {
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            {
                isDrawing = false;
            }
            else
            {
                drawLine(canvas, previousPixel, mousePixel, PENCIL_COLOR, DEFAULT_BRUSH_SIZE);
                previousPixel = mousePixel;
            }
        }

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
