#include <raylib.h>

#include "editor.h"

using namespace std;

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 700;
const int MIN_WINDOW_WIDTH = 960;
const int MIN_WINDOW_HEIGHT = 640;
const int TARGET_FPS = 60;

const int CHECKER_SIZE = 16;
const int INFO_TEXT_SIZE = 18;
const int INFO_MARGIN = 12;
const float KEY_PAN_SPEED = 8.0f;

const Color BACKGROUND_COLOR = { 30, 30, 36, 255 };
const Color CHECKER_LIGHT = { 215, 215, 220, 255 };
const Color CHECKER_DARK = { 175, 175, 182, 255 };
const Color BORDER_COLOR = { 90, 90, 105, 255 };
const Color INFO_TEXT_COLOR = { 225, 225, 232, 255 };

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

// Processes keyboard shortcuts for tools, brush size, and view fitting.
void handleShortcuts(Editor& editor, Rectangle drawingArea)
{
    if (IsKeyPressed(KEY_P))
    {
        editor.setTool(ToolType::Pencil);
    }

    if (IsKeyPressed(KEY_E))
    {
        editor.setTool(ToolType::Eraser);
    }

    if (IsKeyPressed(KEY_LEFT_BRACKET))
    {
        editor.changeBrushSize(-1);
    }

    if (IsKeyPressed(KEY_RIGHT_BRACKET))
    {
        editor.changeBrushSize(1);
    }

    if (IsKeyPressed(KEY_ZERO) || IsKeyPressed(KEY_KP_0))
    {
        editor.fitToArea(drawingArea);
    }

    Vector2 center = {
        drawingArea.x + drawingArea.width / 2.0f,
        drawingArea.y + drawingArea.height / 2.0f
    };

    if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))
    {
        editor.zoomAt(center, 1);
    }

    if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT))
    {
        editor.zoomAt(center, -1);
    }
}

// Pans the canvas smoothly when the user holds the arrow keys.
void handleKeyboardPan(Editor& editor)
{
    Vector2 movement = { 0.0f, 0.0f };

    if (IsKeyDown(KEY_LEFT))
    {
        movement.x += KEY_PAN_SPEED;
    }

    if (IsKeyDown(KEY_RIGHT))
    {
        movement.x -= KEY_PAN_SPEED;
    }

    if (IsKeyDown(KEY_UP))
    {
        movement.y += KEY_PAN_SPEED;
    }

    if (IsKeyDown(KEY_DOWN))
    {
        movement.y -= KEY_PAN_SPEED;
    }

    if (movement.x != 0.0f || movement.y != 0.0f)
    {
        editor.pan(movement);
    }
}

// Opens the PixelForge window and connects input to the Editor.
int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PixelForge");
    SetWindowMinSize(MIN_WINDOW_WIDTH, MIN_WINDOW_HEIGHT);
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);

    Editor editor;
    Rectangle drawingArea = { 0.0f, 0.0f, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) };
    editor.fitToArea(drawingArea);

    const Canvas& initialCanvas = editor.getVisibleCanvas();
    Image blankImage = GenImageColor(initialCanvas.getWidth(), initialCanvas.getHeight(), BLANK);
    Texture2D canvasTexture = LoadTextureFromImage(blankImage);
    UnloadImage(blankImage);
    SetTextureFilter(canvasTexture, TEXTURE_FILTER_POINT);

    while (!WindowShouldClose())
    {
        drawingArea.width = static_cast<float>(GetScreenWidth());
        drawingArea.height = static_cast<float>(GetScreenHeight());

        if (IsWindowResized())
        {
            editor.fitToArea(drawingArea);
        }

        Vector2 mousePosition = GetMousePosition();
        Point mousePixel = { 0, 0 };
        bool isInside = editor.screenToCanvas(mousePosition, mousePixel);
        bool isPanning = IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)
            || (IsKeyDown(KEY_SPACE) && IsMouseButtonDown(MOUSE_BUTTON_LEFT));

        if (!editor.isDrawing())
        {
            handleShortcuts(editor, drawingArea);
            handleKeyboardPan(editor);

            float wheel = GetMouseWheelMove();
            if (wheel > 0.0f)
            {
                editor.zoomAt(mousePosition, 1);
            }
            else if (wheel < 0.0f)
            {
                editor.zoomAt(mousePosition, -1);
            }

            if (isPanning)
            {
                editor.pan(GetMouseDelta());
            }
        }

        if (!isPanning && !IsKeyDown(KEY_SPACE) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isInside)
        {
            editor.beginStroke(mousePixel);
        }
        else if (editor.isDrawing())
        {
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            {
                editor.endStroke();
            }
            else
            {
                editor.continueStroke(mousePixel);
            }
        }

        const Canvas& visibleCanvas = editor.getVisibleCanvas();
        int zoom = editor.getZoom();
        Vector2 origin = editor.getOrigin();
        int originX = static_cast<int>(origin.x);
        int originY = static_cast<int>(origin.y);
        int canvasScreenWidth = visibleCanvas.getWidth() * zoom;
        int canvasScreenHeight = visibleCanvas.getHeight() * zoom;

        UpdateTexture(canvasTexture, visibleCanvas.getPixels().data());

        const char* toolName = "Pencil";
        if (editor.getTool() == ToolType::Eraser)
        {
            toolName = "Eraser";
        }

        BeginDrawing();
        ClearBackground(BACKGROUND_COLOR);
        drawCheckerboard(originX, originY, canvasScreenWidth, canvasScreenHeight);
        DrawTextureEx(canvasTexture, origin, 0.0f, static_cast<float>(zoom), WHITE);
        DrawRectangleLines(originX - 1, originY - 1, canvasScreenWidth + 2, canvasScreenHeight + 2, BORDER_COLOR);
        DrawText(
            TextFormat("Tool: %s | Size: %d | Zoom: %dx   (P: Pencil, E: Eraser, [ ]: Size, =/-: Zoom, Arrows: Pan, 0: Fit)",
                toolName, editor.getBrushSize(), zoom),
            INFO_MARGIN, INFO_MARGIN, INFO_TEXT_SIZE, INFO_TEXT_COLOR
        );
        EndDrawing();
    }

    UnloadTexture(canvasTexture);
    CloseWindow();
    return 0;
}
