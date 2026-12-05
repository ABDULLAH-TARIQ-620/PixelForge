#include <raylib.h>

#include "editor.h"
#include "theme.h"
#include "ui.h"

using namespace std;

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 700;
const int MIN_WINDOW_WIDTH = 960;
const int MIN_WINDOW_HEIGHT = 640;
const int TARGET_FPS = 60;
const float KEY_PAN_SPEED = 8.0f;

// Computes the drawing area rectangle inside the window panels.
Rectangle computeDrawingArea()
{
    return Rectangle{
        static_cast<float>(TOOLBAR_WIDTH),
        static_cast<float>(TOP_BAR_HEIGHT),
        static_cast<float>(GetScreenWidth() - TOOLBAR_WIDTH),
        static_cast<float>(GetScreenHeight() - TOP_BAR_HEIGHT)
    };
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

// Processes keyboard shortcuts for tools, brush size, zoom, and fit.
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

// Handles mouse input for zooming, panning, and painting inside the drawing area.
void handleCanvasInput(Editor& editor, Rectangle drawingArea)
{
    Vector2 mousePosition = GetMousePosition();
    bool isInDrawingArea = CheckCollisionPointRec(mousePosition, drawingArea);
    Point mousePixel = { 0, 0 };
    bool isInsidePixel = editor.screenToCanvas(mousePosition, mousePixel);
    bool isPanning = IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)
        || (IsKeyDown(KEY_SPACE) && IsMouseButtonDown(MOUSE_BUTTON_LEFT));

    if (!editor.isDrawing())
    {
        if (isInDrawingArea)
        {
            float wheel = GetMouseWheelMove();
            if (wheel > 0.0f)
            {
                editor.zoomAt(mousePosition, 1);
            }
            else if (wheel < 0.0f)
            {
                editor.zoomAt(mousePosition, -1);
            }
        }

        if (isPanning && isInDrawingArea)
        {
            editor.pan(GetMouseDelta());
        }
    }

    if (!isPanning && !IsKeyDown(KEY_SPACE) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isInDrawingArea && isInsidePixel)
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
}

// Draws the checkerboard, zoomed canvas texture, and border inside drawingArea.
void drawCanvasArea(const Editor& editor, Texture2D canvasTexture, Rectangle drawingArea)
{
    const Canvas& visibleCanvas = editor.getVisibleCanvas();
    int zoom = editor.getZoom();
    Vector2 origin = editor.getOrigin();
    int originX = static_cast<int>(origin.x);
    int originY = static_cast<int>(origin.y);
    int canvasScreenWidth = visibleCanvas.getWidth() * zoom;
    int canvasScreenHeight = visibleCanvas.getHeight() * zoom;

    BeginScissorMode(
        static_cast<int>(drawingArea.x),
        static_cast<int>(drawingArea.y),
        static_cast<int>(drawingArea.width),
        static_cast<int>(drawingArea.height)
    );

    drawCheckerboard(originX, originY, canvasScreenWidth, canvasScreenHeight);
    DrawTextureEx(canvasTexture, origin, 0.0f, static_cast<float>(zoom), WHITE);
    DrawRectangleLines(originX - 1, originY - 1, canvasScreenWidth + 2, canvasScreenHeight + 2, CANVAS_BORDER);

    EndScissorMode();
}

// Opens the PixelForge window and runs the editor loop.
int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PixelForge");
    SetWindowMinSize(MIN_WINDOW_WIDTH, MIN_WINDOW_HEIGHT);
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);

    Editor editor;
    Rectangle drawingArea = computeDrawingArea();
    editor.fitToArea(drawingArea);

    const Canvas& initialCanvas = editor.getVisibleCanvas();
    Image blankImage = GenImageColor(initialCanvas.getWidth(), initialCanvas.getHeight(), BLANK);
    Texture2D canvasTexture = LoadTextureFromImage(blankImage);
    UnloadImage(blankImage);
    SetTextureFilter(canvasTexture, TEXTURE_FILTER_POINT);

    while (!WindowShouldClose())
    {
        drawingArea = computeDrawingArea();

        if (IsWindowResized())
        {
            editor.fitToArea(drawingArea);
        }

        if (!editor.isDrawing())
        {
            handleShortcuts(editor, drawingArea);
            handleKeyboardPan(editor);
        }

        handleCanvasInput(editor, drawingArea);

        UpdateTexture(canvasTexture, editor.getVisibleCanvas().getPixels().data());

        Rectangle topBar = { 0.0f, 0.0f, static_cast<float>(GetScreenWidth()), static_cast<float>(TOP_BAR_HEIGHT) };
        Rectangle toolbar = {
            0.0f,
            static_cast<float>(TOP_BAR_HEIGHT),
            static_cast<float>(TOOLBAR_WIDTH),
            static_cast<float>(GetScreenHeight() - TOP_BAR_HEIGHT)
        };

        BeginDrawing();
        ClearBackground(THEME_BG);
        drawCanvasArea(editor, canvasTexture, drawingArea);
        drawToolbar(toolbar, editor);
        drawTopBar(topBar, editor, drawingArea);
        EndDrawing();
    }

    UnloadTexture(canvasTexture);
    CloseWindow();
    return 0;
}
