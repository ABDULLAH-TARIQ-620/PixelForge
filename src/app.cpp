// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include <raylib.h>

#include "app.h"
#include "fileio.h"
#include "theme.h"
#include "ui.h"

using namespace std;

const float KEY_PAN_SPEED = 8.0f;
const int MIN_GRID_ZOOM = 6;

// Creates a point-filtered GPU texture matching width and height.
static Texture2D createCanvasTexture(int width, int height)
{
    Image blankImage = GenImageColor(width, height, BLANK);
    Texture2D texture = LoadTextureFromImage(blankImage);
    UnloadImage(blankImage);
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    return texture;
}

// Initializes folders, UI assets, editor state, view fit, and canvas texture.
App::App()
{
    initUiTheme();

    toast = { "", 0.0f, false };
    string folderError;
    if (!ensureProjectFolders(folderError))
    {
        toast.message = folderError;
        toast.secondsLeft = 3.5f;
        toast.isError = true;
    }

    activeSlider = -1;
    activeMouseButton = -1;
    wantsToQuit = false;
    wasCloseDown = false;
    needsViewFit = false;
    isCustomCursorHidden = false;

    Rectangle drawingArea = computeDrawingArea();
    editor.fitToArea(drawingArea);

    textureWidth = editor.getVisibleCanvas().getWidth();
    textureHeight = editor.getVisibleCanvas().getHeight();
    canvasTexture = createCanvasTexture(textureWidth, textureHeight);
}

// Returns true once the user has confirmed closing the window.
bool App::shouldQuit() const
{
    return wantsToQuit;
}

// Releases the GPU texture and UI assets before closing the window.
void App::unload()
{
    if (isCustomCursorHidden)
    {
        ShowCursor();
        isCustomCursorHidden = false;
    }

    UnloadTexture(canvasTexture);
    unloadUiTheme();
}

// Computes the drawing area rectangle inside the surrounding panels.
Rectangle App::computeDrawingArea() const
{
    return Rectangle{
        static_cast<float>(TOOLBAR_WIDTH),
        static_cast<float>(TOP_BAR_HEIGHT),
        static_cast<float>(GetScreenWidth() - TOOLBAR_WIDTH - COLOR_PANEL_WIDTH),
        static_cast<float>(GetScreenHeight() - TOP_BAR_HEIGHT - STATUS_BAR_HEIGHT)
    };
}

// Recreates canvasTexture whenever a New or Open changes the grid dimensions.
void App::syncTextureSize(Rectangle drawingArea)
{
    const Canvas& visibleCanvas = editor.getVisibleCanvas();
    if (visibleCanvas.getWidth() == textureWidth && visibleCanvas.getHeight() == textureHeight)
    {
        return;
    }

    UnloadTexture(canvasTexture);
    textureWidth = visibleCanvas.getWidth();
    textureHeight = visibleCanvas.getHeight();
    canvasTexture = createCanvasTexture(textureWidth, textureHeight);
    editor.fitToArea(drawingArea);
}

// Saves directly to the active file, or opens Save As if untitled or forced.
void App::triggerSave(bool forceAskName)
{
    if (!forceAskName && !editor.getProjectPath().empty())
    {
        string errorMessage;
        if (editor.saveProject(editor.getProjectName(), errorMessage))
        {
            toast.message = "Saved " + editor.getProjectName() + ".pxf";
            toast.secondsLeft = 2.8f;
            toast.isError = false;
        }
        else
        {
            toast.message = errorMessage;
            toast.secondsLeft = 2.8f;
            toast.isError = true;
        }
        return;
    }

    dialogs.openSaveDialog(editor.getProjectName());
}

// Processes Ctrl+key shortcuts for files and undo/redo.
void App::handleCtrlShortcuts(bool isShiftDown)
{
    if (IsKeyPressed(KEY_Z))
    {
        editor.undo();
    }
    else if (IsKeyPressed(KEY_Y))
    {
        editor.redo();
    }
    else if (IsKeyPressed(KEY_N))
    {
        dialogs.requestAction(PendingAction::NewCanvas, editor, toast);
    }
    else if (IsKeyPressed(KEY_S))
    {
        triggerSave(isShiftDown);
    }
    else if (IsKeyPressed(KEY_O))
    {
        dialogs.requestAction(PendingAction::OpenProject, editor, toast);
    }
    else if (IsKeyPressed(KEY_E))
    {
        dialogs.openExportDialog(editor.getProjectName());
    }
}

// Processes keyboard shortcuts for files, history, tools, colors, grid, and zoom.
void App::handleShortcuts(Rectangle drawingArea)
{
    bool isCtrlDown = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    bool isShiftDown = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

    if (isCtrlDown)
    {
        handleCtrlShortcuts(isShiftDown);
        return;
    }

    if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_B))
    {
        editor.setTool(ToolType::Pencil);
    }

    if (IsKeyPressed(KEY_E))
    {
        editor.setTool(ToolType::Eraser);
    }

    if (IsKeyPressed(KEY_L))
    {
        editor.setTool(ToolType::Line);
    }

    if (IsKeyPressed(KEY_R))
    {
        editor.setTool(ToolType::Rectangle);
    }

    if (IsKeyPressed(KEY_O))
    {
        editor.setTool(ToolType::Ellipse);
    }

    if (IsKeyPressed(KEY_F))
    {
        editor.setTool(ToolType::Fill);
    }

    if (IsKeyPressed(KEY_T))
    {
        editor.toggleFilledShapes();
    }

    if (IsKeyPressed(KEY_I))
    {
        editor.setTool(ToolType::Eyedropper);
    }

    if (IsKeyPressed(KEY_X))
    {
        editor.swapColors();
    }

    if (IsKeyPressed(KEY_G))
    {
        editor.toggleGrid();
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
void App::handleKeyboardPan()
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

// Handles mouse wheel zoom, panning, and strokes inside drawingArea.
void App::handleCanvasInput(Rectangle drawingArea)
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

    if (!editor.isDrawing() && !isPanning && !IsKeyDown(KEY_SPACE) && isInDrawingArea && isInsidePixel)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            activeMouseButton = MOUSE_BUTTON_LEFT;
            editor.beginStroke(mousePixel, false);
        }
        else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
        {
            activeMouseButton = MOUSE_BUTTON_RIGHT;
            editor.beginStroke(mousePixel, true);
        }
    }
    else if (editor.isDrawing())
    {
        if (IsKeyPressed(KEY_ESCAPE))
        {
            editor.cancelShape();
            activeMouseButton = -1;
        }
        else if (!IsMouseButtonDown(activeMouseButton))
        {
            editor.endStroke();
            activeMouseButton = -1;
        }
        else
        {
            editor.continueStroke(mousePixel);
        }
    }
}

// Draws subtle pixel grid lines when grid is enabled and zoom >= 6.
void App::drawGrid(int originX, int originY, int width, int height, int zoom) const
{
    if (!editor.getGridVisible() || zoom < MIN_GRID_ZOOM)
    {
        return;
    }

    Color gridColor = { 45, 48, 62, 95 };
    int screenWidth = width * zoom;
    int screenHeight = height * zoom;

    for (int x = 1; x < width; x++)
    {
        int lineX = originX + x * zoom;
        DrawLine(lineX, originY, lineX, originY + screenHeight, gridColor);
    }

    for (int y = 1; y < height; y++)
    {
        int lineY = originY + y * zoom;
        DrawLine(originX, lineY, originX + screenWidth, lineY, gridColor);
    }
}

// Draws a crisp outline showing the squares the active brush will affect.
void App::drawHoverCursor(int originX, int originY, int zoom, Point hoveredPixel) const
{
    int brushSize = 1;
    ToolType tool = editor.getTool();
    if (tool != ToolType::Fill && tool != ToolType::Eyedropper)
    {
        brushSize = editor.getBrushSize();
    }

    int left = hoveredPixel.x - brushSize / 2;
    int top = hoveredPixel.y - brushSize / 2;
    int boxX = originX + left * zoom;
    int boxY = originY + top * zoom;
    int boxSize = brushSize * zoom;

    DrawRectangleLines(boxX - 1, boxY - 1, boxSize + 2, boxSize + 2, Color{ 20, 20, 26, 200 });
    DrawRectangleLines(boxX, boxY, boxSize, boxSize, WHITE);
}

// Draws a studio gradient and subtle dot grid behind the canvas workspace.
void App::drawWorkspaceBackground(Rectangle drawingArea) const
{
    int startX = static_cast<int>(drawingArea.x);
    int startY = static_cast<int>(drawingArea.y);
    int areaWidth = static_cast<int>(drawingArea.width);
    int areaHeight = static_cast<int>(drawingArea.height);

    DrawRectangleGradientV(startX, startY, areaWidth, areaHeight, THEME_WORKSPACE_TOP, THEME_WORKSPACE_BOTTOM);

    const int dotSpacing = 24;
    for (int y = startY + dotSpacing / 2; y < startY + areaHeight; y += dotSpacing)
    {
        for (int x = startX + dotSpacing / 2; x < startX + areaWidth; x += dotSpacing)
        {
            DrawRectangle(x, y, 2, 2, THEME_WORKSPACE_DOT);
        }
    }
}

// Draws checkerboard, canvas texture, pixel grid, hover cursor, and border.
void App::drawCanvasArea(Rectangle drawingArea, Point hoveredPixel, bool hasHoveredPixel) const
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

    drawWorkspaceBackground(drawingArea);
    DrawRectangle(originX + 4, originY + 6, canvasScreenWidth + 6, canvasScreenHeight + 6, Color{ 8, 9, 14, 75 });
    DrawRectangle(originX + 4, originY + 4, canvasScreenWidth, canvasScreenHeight, Color{ 8, 9, 14, 140 });
    drawCheckerboard(originX, originY, canvasScreenWidth, canvasScreenHeight, CHECKER_SIZE);
    DrawTextureEx(canvasTexture, origin, 0.0f, static_cast<float>(zoom), WHITE);
    drawGrid(originX, originY, visibleCanvas.getWidth(), visibleCanvas.getHeight(), zoom);

    if (hasHoveredPixel)
    {
        drawHoverCursor(originX, originY, zoom, hoveredPixel);
    }

    DrawRectangleLines(originX - 1, originY - 1, canvasScreenWidth + 2, canvasScreenHeight + 2, CANVAS_BORDER);
    EndScissorMode();
}

// Runs one full frame of input, texture sync, and rendering.
void App::frame()
{
    bool closeDown = WindowShouldClose();
    if (closeDown && !wasCloseDown)
    {
        dialogs.requestAction(PendingAction::QuitApp, editor, toast);
        if (!editor.hasUnsaved() && !dialogs.isOpen())
        {
            wantsToQuit = true;
        }
    }
    wasCloseDown = closeDown;

    Rectangle drawingArea = computeDrawingArea();

    if (IsWindowResized() || needsViewFit)
    {
        editor.fitToArea(drawingArea);
        needsViewFit = false;
    }

    if (!dialogs.isOpen())
    {
        if (!editor.isDrawing() && activeSlider == -1)
        {
            handleShortcuts(drawingArea);
            handleKeyboardPan();
            handleCanvasInput(drawingArea);
        }
        else if (editor.isDrawing())
        {
            handleCanvasInput(drawingArea);
        }
    }

    syncTextureSize(drawingArea);
    UpdateTexture(canvasTexture, editor.getVisibleCanvas().getPixels().data());

    Point hoveredPixel = { 0, 0 };
    Vector2 mousePos = GetMousePosition();
    bool hasHoveredPixel = !dialogs.isOpen()
        && CheckCollisionPointRec(mousePos, drawingArea)
        && editor.screenToCanvas(mousePos, hoveredPixel);

    float panelHeight = static_cast<float>(GetScreenHeight() - TOP_BAR_HEIGHT - STATUS_BAR_HEIGHT);
    Rectangle topBar = { 0.0f, 0.0f, static_cast<float>(GetScreenWidth()), static_cast<float>(TOP_BAR_HEIGHT) };
    Rectangle toolbar = { 0.0f, static_cast<float>(TOP_BAR_HEIGHT), static_cast<float>(TOOLBAR_WIDTH), panelHeight };
    Rectangle colorPanel = { static_cast<float>(GetScreenWidth() - COLOR_PANEL_WIDTH), static_cast<float>(TOP_BAR_HEIGHT), static_cast<float>(COLOR_PANEL_WIDTH), panelHeight };
    Rectangle statusBar = { 0.0f, static_cast<float>(GetScreenHeight() - STATUS_BAR_HEIGHT), static_cast<float>(GetScreenWidth()), static_cast<float>(STATUS_BAR_HEIGHT) };

    bool canClickPanels = !dialogs.isOpen() && !editor.isDrawing() && activeSlider == -1;
    bool showSpriteCursor = !dialogs.isOpen()
        && CheckCollisionPointRec(mousePos, drawingArea)
        && hasToolCursorSprite(editor.getTool());

    if (showSpriteCursor && !isCustomCursorHidden)
    {
        HideCursor();
        isCustomCursorHidden = true;
    }
    else if (!showSpriteCursor && isCustomCursorHidden)
    {
        ShowCursor();
        isCustomCursorHidden = false;
    }

    BeginDrawing();
    ClearBackground(THEME_BG);
    drawCanvasArea(drawingArea, hoveredPixel, hasHoveredPixel);
    drawToolbar(toolbar, editor, canClickPanels);
    drawColorPanel(colorPanel, editor, activeSlider, !dialogs.isOpen() && !editor.isDrawing());
    drawStatusBar(statusBar, editor, hoveredPixel, hasHoveredPixel);
    TopBarAction topAction = drawTopBar(topBar, editor, drawingArea, canClickPanels);

    if (topAction == TopBarAction::New)
    {
        dialogs.requestAction(PendingAction::NewCanvas, editor, toast);
    }
    else if (topAction == TopBarAction::Open)
    {
        dialogs.requestAction(PendingAction::OpenProject, editor, toast);
    }
    else if (topAction == TopBarAction::Save)
    {
        triggerSave(false);
    }
    else if (topAction == TopBarAction::Export)
    {
        dialogs.openExportDialog(editor.getProjectName());
    }

    if (showSpriteCursor)
    {
        drawToolCursorSprite(editor.getTool(), mousePos);
    }

    dialogs.updateAndDraw(editor, toast, wantsToQuit, needsViewFit);
    drawToast(toast);
    EndDrawing();
}
