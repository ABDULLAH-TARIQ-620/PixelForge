#include <raylib.h>

#include "theme.h"
#include "ui.h"

using namespace std;

// Draws one button and returns true on the frame the user clicks it.
bool drawButton(Rectangle bounds, const char* label, bool isSelected)
{
    Vector2 mousePosition = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePosition, bounds);

    Color backgroundColor = THEME_BUTTON;
    Color borderColor = THEME_PANEL_BORDER;

    if (isSelected)
    {
        backgroundColor = THEME_BUTTON_ACTIVE;
        borderColor = THEME_ACCENT;
    }
    else if (isHovered)
    {
        backgroundColor = THEME_BUTTON_HOVER;
    }

    DrawRectangleRec(bounds, backgroundColor);
    DrawRectangleLinesEx(bounds, 1.0f, borderColor);

    int textWidth = MeasureText(label, UI_FONT_SIZE);
    int textX = static_cast<int>(bounds.x + (bounds.width - static_cast<float>(textWidth)) / 2.0f);
    int textY = static_cast<int>(bounds.y + (bounds.height - static_cast<float>(UI_FONT_SIZE)) / 2.0f);
    DrawText(label, textX, textY, UI_FONT_SIZE, THEME_TEXT);

    return isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Draws the top bar with the app title and view zoom controls.
void drawTopBar(Rectangle bounds, Editor& editor, Rectangle drawingArea)
{
    DrawRectangleRec(bounds, THEME_PANEL);
    DrawRectangle(0, static_cast<int>(bounds.height) - 1, static_cast<int>(bounds.width), 1, THEME_PANEL_BORDER);

    int titleY = static_cast<int>((bounds.height - static_cast<float>(TITLE_FONT_SIZE)) / 2.0f);
    DrawText("PixelForge", PANEL_PADDING + 4, titleY, TITLE_FONT_SIZE, THEME_TEXT);

    float buttonY = (bounds.height - static_cast<float>(BUTTON_HEIGHT)) / 2.0f;
    Rectangle fitButton = { bounds.width - 74.0f, buttonY, 64.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle zoomInButton = { fitButton.x - 48.0f, buttonY, 40.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle zoomOutButton = { zoomInButton.x - 48.0f, buttonY, 40.0f, static_cast<float>(BUTTON_HEIGHT) };

    const char* zoomLabel = TextFormat("%d%%", editor.getZoom() * 100);
    int zoomTextWidth = MeasureText(zoomLabel, UI_FONT_SIZE);
    int zoomTextX = static_cast<int>(zoomOutButton.x) - zoomTextWidth - 14;
    int zoomTextY = static_cast<int>((bounds.height - static_cast<float>(UI_FONT_SIZE)) / 2.0f);
    DrawText(zoomLabel, zoomTextX, zoomTextY, UI_FONT_SIZE, THEME_TEXT_DIM);

    Vector2 areaCenter = {
        drawingArea.x + drawingArea.width / 2.0f,
        drawingArea.y + drawingArea.height / 2.0f
    };

    bool canClick = !editor.isDrawing();

    if (drawButton(zoomOutButton, "-", false) && canClick)
    {
        editor.zoomAt(areaCenter, -1);
    }

    if (drawButton(zoomInButton, "+", false) && canClick)
    {
        editor.zoomAt(areaCenter, 1);
    }

    if (drawButton(fitButton, "Fit", false) && canClick)
    {
        editor.fitToArea(drawingArea);
    }
}

// Draws the left toolbar with tool buttons and brush size buttons.
void drawToolbar(Rectangle bounds, Editor& editor)
{
    DrawRectangleRec(bounds, THEME_PANEL);
    DrawRectangle(
        static_cast<int>(bounds.width) - 1,
        static_cast<int>(bounds.y),
        1,
        static_cast<int>(bounds.height),
        THEME_PANEL_BORDER
    );

    float buttonWidth = bounds.width - static_cast<float>(PANEL_PADDING * 2);
    float currentY = bounds.y + static_cast<float>(PANEL_PADDING);
    bool canClick = !editor.isDrawing();

    DrawText("TOOLS", PANEL_PADDING, static_cast<int>(currentY), 12, THEME_TEXT_DIM);
    currentY += 20.0f;

    Rectangle pencilButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(pencilButton, "Pencil", editor.getTool() == ToolType::Pencil) && canClick)
    {
        editor.setTool(ToolType::Pencil);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + BUTTON_GAP);

    Rectangle eraserButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(eraserButton, "Eraser", editor.getTool() == ToolType::Eraser) && canClick)
    {
        editor.setTool(ToolType::Eraser);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + PANEL_PADDING * 2);

    DrawText("BRUSH", PANEL_PADDING, static_cast<int>(currentY), 12, THEME_TEXT_DIM);
    currentY += 20.0f;

    for (int i = 0; i < BRUSH_SIZE_COUNT; i++)
    {
        int brushWidth = BRUSH_SIZES[i];
        Rectangle sizeButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
        const char* label = TextFormat("%d px", brushWidth);

        if (drawButton(sizeButton, label, editor.getBrushSize() == brushWidth) && canClick)
        {
            editor.setBrushSize(brushWidth);
        }

        currentY += static_cast<float>(BUTTON_HEIGHT + BUTTON_GAP);
    }
}
