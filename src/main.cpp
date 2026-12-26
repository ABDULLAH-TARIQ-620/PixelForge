#include <raylib.h>

#include "dialogs.h"
#include "editor.h"
#include "fileio.h"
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
        static_cast<float>(GetScreenWidth() - TOOLBAR_WIDTH - COLOR_PANEL_WIDTH),
        static_cast<float>(GetScreenHeight() - TOP_BAR_HEIGHT)
    };
}

// Creates a point-filtered GPU texture matching width and height.
Texture2D createCanvasTexture(int width, int height)
{
    Image blankImage = GenImageColor(width, height, BLANK);
    Texture2D texture = LoadTextureFromImage(blankImage);
    UnloadImage(blankImage);
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    return texture;
}

// Triggers Save or Save As depending on whether the project already has a file.
void triggerSave(Editor& editor, Dialogs& dialogs, Toast& toast, bool forceAskName)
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

// Processes keyboard shortcuts for files, history, tools, colors, and zoom.
void handleShortcuts(Editor& editor, Dialogs& dialogs, Toast& toast, Rectangle drawingArea)
{
    bool isCtrlDown = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    bool isShiftDown = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

    if (isCtrlDown)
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
            triggerSave(editor, dialogs, toast, isShiftDown);
        }
        else if (IsKeyPressed(KEY_O))
        {
            dialogs.requestAction(PendingAction::OpenProject, editor, toast);
        }
        else if (IsKeyPressed(KEY_E))
        {
            dialogs.openExportDialog(editor.getProjectName());
        }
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

// Handles mouse input for zooming, panning, and painting inside drawingArea.
void handleCanvasInput(Editor& editor, Rectangle drawingArea, int& activeMouseButton)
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

    drawCheckerboard(originX, originY, canvasScreenWidth, canvasScreenHeight, CHECKER_SIZE);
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
    ChangeDirectory(GetApplicationDirectory());

    Toast toast = { "", 0.0f, false };
    string folderError;
    if (!ensureProjectFolders(folderError))
    {
        toast.message = folderError;
        toast.secondsLeft = 3.5f;
        toast.isError = true;
    }

    Editor editor;
    Dialogs dialogs;
    Rectangle drawingArea = computeDrawingArea();
    editor.fitToArea(drawingArea);

    int textureWidth = editor.getVisibleCanvas().getWidth();
    int textureHeight = editor.getVisibleCanvas().getHeight();
    Texture2D canvasTexture = createCanvasTexture(textureWidth, textureHeight);

    int activeSlider = -1;
    int activeMouseButton = -1;
    bool wantsToQuit = false;
    bool wasCloseDown = false;
    bool needsViewFit = false;

    while (!wantsToQuit)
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

        drawingArea = computeDrawingArea();

        if (IsWindowResized() || needsViewFit)
        {
            editor.fitToArea(drawingArea);
            needsViewFit = false;
        }

        if (!dialogs.isOpen())
        {
            if (!editor.isDrawing() && activeSlider == -1)
            {
                handleShortcuts(editor, dialogs, toast, drawingArea);
                handleKeyboardPan(editor);
                handleCanvasInput(editor, drawingArea, activeMouseButton);
            }
            else if (editor.isDrawing())
            {
                handleCanvasInput(editor, drawingArea, activeMouseButton);
            }
        }

        const Canvas& visibleCanvas = editor.getVisibleCanvas();
        if (visibleCanvas.getWidth() != textureWidth || visibleCanvas.getHeight() != textureHeight)
        {
            UnloadTexture(canvasTexture);
            textureWidth = visibleCanvas.getWidth();
            textureHeight = visibleCanvas.getHeight();
            canvasTexture = createCanvasTexture(textureWidth, textureHeight);
            editor.fitToArea(drawingArea);
        }

        UpdateTexture(canvasTexture, visibleCanvas.getPixels().data());

        Rectangle topBar = { 0.0f, 0.0f, static_cast<float>(GetScreenWidth()), static_cast<float>(TOP_BAR_HEIGHT) };
        Rectangle toolbar = {
            0.0f,
            static_cast<float>(TOP_BAR_HEIGHT),
            static_cast<float>(TOOLBAR_WIDTH),
            static_cast<float>(GetScreenHeight() - TOP_BAR_HEIGHT)
        };
        Rectangle colorPanel = {
            static_cast<float>(GetScreenWidth() - COLOR_PANEL_WIDTH),
            static_cast<float>(TOP_BAR_HEIGHT),
            static_cast<float>(COLOR_PANEL_WIDTH),
            static_cast<float>(GetScreenHeight() - TOP_BAR_HEIGHT)
        };

        bool canClickPanels = !dialogs.isOpen() && !editor.isDrawing() && activeSlider == -1;

        BeginDrawing();
        ClearBackground(THEME_BG);
        drawCanvasArea(editor, canvasTexture, drawingArea);
        drawToolbar(toolbar, editor, canClickPanels);
        drawColorPanel(colorPanel, editor, activeSlider, !dialogs.isOpen() && !editor.isDrawing());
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
            triggerSave(editor, dialogs, toast, false);
        }
        else if (topAction == TopBarAction::Export)
        {
            dialogs.openExportDialog(editor.getProjectName());
        }

        dialogs.updateAndDraw(editor, toast, wantsToQuit, needsViewFit);
        drawToast(toast);
        EndDrawing();
    }

    UnloadTexture(canvasTexture);
    CloseWindow();
    return 0;
}
