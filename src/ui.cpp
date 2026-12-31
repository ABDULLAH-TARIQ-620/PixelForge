// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include <cmath>
#include <raylib.h>

#include "theme.h"
#include "ui.h"

using namespace std;

const int PALETTE_COLUMNS = 4;
const int SWATCH_CHECKER_SIZE = 8;
const float SLIDER_HEIGHT = 24.0f;
const float PALETTE_ROW_HEIGHT = 38.0f;
const float UI_FONT_SPACING = 0.5f;

static Font uiFont;
static bool hasCustomFont = false;
static Texture2D brushIconTexture;
static bool hasBrushIcon = false;
static Texture2D eraserIconTexture;
static bool hasEraserIcon = false;

// Loads a sprite PNG, crops empty margins, and returns a crisp GPU texture.
static bool loadCroppedSprite(const char* primaryPath, const char* fallbackPath, Texture2D& outTexture, bool setAppIcon)
{
    const char* chosenPath = nullptr;
    if (FileExists(primaryPath))
    {
        chosenPath = primaryPath;
    }
    else if (FileExists(fallbackPath))
    {
        chosenPath = fallbackPath;
    }

    if (chosenPath == nullptr)
    {
        return false;
    }

    Image iconImage = LoadImage(chosenPath);
    Rectangle bounds = GetImageAlphaBorder(iconImage, 0.01f);
    if (bounds.width > 0.0f && bounds.height > 0.0f)
    {
        ImageCrop(&iconImage, bounds);
    }

    if (setAppIcon)
    {
        SetWindowIcon(iconImage);
    }

    outTexture = LoadTextureFromImage(iconImage);
    SetTextureFilter(outTexture, TEXTURE_FILTER_POINT);
    UnloadImage(iconImage);
    return true;
}

// Loads the smooth Calibri font (with fallbacks) and the Brush/Eraser sprites.
void initUiTheme()
{
    const char* fontPaths[4] = {
        "assets/ui_font.ttf",
        "C:\\Windows\\Fonts\\calibri.ttf",
        "C:\\Windows\\Fonts\\Candara.ttf",
        "C:\\Windows\\Fonts\\segoeui.ttf"
    };

    hasCustomFont = false;
    for (int i = 0; i < 4; i++)
    {
        if (FileExists(fontPaths[i]))
        {
            uiFont = LoadFontEx(fontPaths[i], 36, nullptr, 0);
            SetTextureFilter(uiFont.texture, TEXTURE_FILTER_BILINEAR);
            hasCustomFont = true;
            break;
        }
    }

    if (!hasCustomFont)
    {
        uiFont = GetFontDefault();
    }

    hasBrushIcon = loadCroppedSprite("assets/brush.png", "exports/Brush.png", brushIconTexture, true);
    hasEraserIcon = loadCroppedSprite("assets/eraser.png", "exports/eraser.png", eraserIconTexture, false);
}

// Releases the loaded UI font and tool sprite textures before closing.
void unloadUiTheme()
{
    if (hasCustomFont)
    {
        UnloadFont(uiFont);
        hasCustomFont = false;
    }

    if (hasBrushIcon)
    {
        UnloadTexture(brushIconTexture);
        hasBrushIcon = false;
    }

    if (hasEraserIcon)
    {
        UnloadTexture(eraserIconTexture);
        hasEraserIcon = false;
    }
}

// Draws smooth UI text using the loaded rounded font.
void drawUiText(const char* text, int x, int y, int fontSize, Color color)
{
    if (!hasCustomFont)
    {
        DrawText(text, x, y, fontSize, color);
        return;
    }

    Vector2 pos = { static_cast<float>(x), static_cast<float>(y) };
    DrawTextEx(uiFont, text, pos, static_cast<float>(fontSize), UI_FONT_SPACING, color);
}

// Measures text width in pixels for the loaded UI font.
int measureUiText(const char* text, int fontSize)
{
    if (!hasCustomFont)
    {
        return MeasureText(text, fontSize);
    }

    Vector2 measured = MeasureTextEx(uiFont, text, static_cast<float>(fontSize), UI_FONT_SPACING);
    return static_cast<int>(measured.x);
}

// Draws a sprite texture inside destRect.
static void drawSpriteTexture(Texture2D sprite, Rectangle destRect)
{
    Rectangle source = {
        0.0f,
        0.0f,
        static_cast<float>(sprite.width),
        static_cast<float>(sprite.height)
    };
    DrawTexturePro(sprite, source, destRect, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
}

// Returns true when a custom sprite cursor is loaded for the given tool.
bool hasToolCursorSprite(ToolType tool)
{
    if (tool == ToolType::Pencil)
    {
        return hasBrushIcon;
    }

    if (tool == ToolType::Eraser)
    {
        return hasEraserIcon;
    }

    return false;
}

// Draws the custom brush or eraser sprite with its working tip on mousePosition.
void drawToolCursorSprite(ToolType tool, Vector2 mousePosition)
{
    if (tool == ToolType::Pencil && hasBrushIcon)
    {
        float cursorSize = 32.0f;
        // Align the top-right paint tip of the brush sprite to mousePosition.
        Rectangle dest = {
            mousePosition.x - cursorSize * 0.82f,
            mousePosition.y - cursorSize * 0.12f,
            cursorSize,
            cursorSize
        };
        drawSpriteTexture(brushIconTexture, dest);
        return;
    }

    if (tool == ToolType::Eraser && hasEraserIcon)
    {
        float cursorSize = 28.0f;
        // Align the bottom-left pink rubber corner of the eraser sprite to mousePosition.
        Rectangle dest = {
            mousePosition.x - cursorSize * 0.18f,
            mousePosition.y - cursorSize * 0.82f,
            cursorSize,
            cursorSize
        };
        drawSpriteTexture(eraserIconTexture, dest);
    }
}

// Draws a checkerboard inside the given rectangle using squareSize tiles.
void drawCheckerboard(int originX, int originY, int areaWidth, int areaHeight, int squareSize)
{
    int rows = (areaHeight + squareSize - 1) / squareSize;
    int columns = (areaWidth + squareSize - 1) / squareSize;

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < columns; col++)
        {
            int drawX = originX + col * squareSize;
            int drawY = originY + row * squareSize;
            int rectWidth = squareSize;
            int rectHeight = squareSize;

            if (drawX + rectWidth > originX + areaWidth)
            {
                rectWidth = (originX + areaWidth) - drawX;
            }

            if (drawY + rectHeight > originY + areaHeight)
            {
                rectHeight = (originY + areaHeight) - drawY;
            }

            Color squareColor = CHECKER_DARK;

            if ((row + col) % 2 == 0)
            {
                squareColor = CHECKER_LIGHT;
            }

            DrawRectangle(drawX, drawY, rectWidth, rectHeight, squareColor);
        }
    }
}

// Draws one button with rounded corners and returns true on click.
bool drawButton(Rectangle bounds, const char* label, bool isSelected)
{
    return drawActionButton(bounds, label, isSelected, true);
}

// Draws one button that can appear dimmed when disabled.
bool drawActionButton(Rectangle bounds, const char* label, bool isSelected, bool isEnabled)
{
    Vector2 mousePosition = GetMousePosition();
    bool isHovered = isEnabled && CheckCollisionPointRec(mousePosition, bounds);

    Color backgroundColor = THEME_BUTTON;
    Color borderColor = THEME_PANEL_BORDER;
    Color textColor = THEME_TEXT;

    if (!isEnabled)
    {
        backgroundColor = THEME_PANEL;
        textColor = THEME_TEXT_DIM;
    }
    else if (isSelected)
    {
        backgroundColor = THEME_BUTTON_ACTIVE;
        borderColor = THEME_ACCENT;
    }
    else if (isHovered)
    {
        backgroundColor = THEME_BUTTON_HOVER;
    }

    DrawRectangleRounded(bounds, 0.25f, 6, backgroundColor);
    DrawRectangleRoundedLinesEx(bounds, 0.25f, 6, 1.0f, borderColor);

    int textWidth = measureUiText(label, UI_FONT_SIZE);
    int textX = static_cast<int>(bounds.x + (bounds.width - static_cast<float>(textWidth)) / 2.0f);
    int textY = static_cast<int>(bounds.y + (bounds.height - static_cast<float>(UI_FONT_SIZE)) / 2.0f);
    drawUiText(label, textX, textY, UI_FONT_SIZE, textColor);

    return isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Draws a toolbar button with a sprite icon beside its label when available.
static bool drawIconToolButton(Rectangle bounds, const char* label, bool isSelected, bool hasIcon, Texture2D iconTexture)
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

    DrawRectangleRounded(bounds, 0.25f, 6, backgroundColor);
    DrawRectangleRoundedLinesEx(bounds, 0.25f, 6, 1.0f, borderColor);

    if (hasIcon)
    {
        drawSpriteTexture(iconTexture, Rectangle{ bounds.x + 7.0f, bounds.y + 5.0f, 18.0f, 18.0f });
        int textX = static_cast<int>(bounds.x + 30.0f);
        int textY = static_cast<int>(bounds.y + (bounds.height - static_cast<float>(UI_FONT_SIZE)) / 2.0f);
        drawUiText(label, textX, textY, UI_FONT_SIZE, THEME_TEXT);
    }
    else
    {
        int textWidth = measureUiText(label, UI_FONT_SIZE);
        int textX = static_cast<int>(bounds.x + (bounds.width - static_cast<float>(textWidth)) / 2.0f);
        int textY = static_cast<int>(bounds.y + (bounds.height - static_cast<float>(UI_FONT_SIZE)) / 2.0f);
        drawUiText(label, textX, textY, UI_FONT_SIZE, THEME_TEXT);
    }

    return isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Draws the top bar with logo sprite, file, history, and view zoom controls.
TopBarAction drawTopBar(Rectangle bounds, Editor& editor, Rectangle drawingArea, bool canClick)
{
    TopBarAction action = TopBarAction::None;

    DrawRectangleRec(bounds, THEME_PANEL);
    DrawRectangle(0, static_cast<int>(bounds.height) - 1, static_cast<int>(bounds.width), 1, THEME_PANEL_BORDER);

    if (hasBrushIcon)
    {
        Rectangle logoBadge = { 10.0f, (bounds.height - 32.0f) / 2.0f, 32.0f, 32.0f };
        DrawRectangleRounded(logoBadge, 0.25f, 6, THEME_BG);
        DrawRectangleRoundedLinesEx(logoBadge, 0.25f, 6, 1.0f, THEME_PANEL_BORDER);
        drawSpriteTexture(brushIconTexture, Rectangle{ logoBadge.x + 4.0f, logoBadge.y + 4.0f, 24.0f, 24.0f });
    }
    else
    {
        DrawRectangleRounded(Rectangle{ 10.0f, (bounds.height - 22.0f) / 2.0f, 6.0f, 22.0f }, 0.5f, 4, THEME_BUTTON_ACTIVE);
    }

    int titleX = 22;
    if (hasBrushIcon)
    {
        titleX = 48;
    }
    int titleY = static_cast<int>((bounds.height - static_cast<float>(TITLE_FONT_SIZE)) / 2.0f);
    drawUiText("PixelForge", titleX, titleY, TITLE_FONT_SIZE, THEME_TEXT);

    float buttonY = (bounds.height - static_cast<float>(BUTTON_HEIGHT)) / 2.0f;
    Rectangle newButton = { 164.0f, buttonY, 50.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle openButton = { 220.0f, buttonY, 56.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle saveButton = { 282.0f, buttonY, 54.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle exportButton = { 342.0f, buttonY, 64.0f, static_cast<float>(BUTTON_HEIGHT) };

    DrawRectangle(414, static_cast<int>(buttonY), 1, BUTTON_HEIGHT, THEME_PANEL_BORDER);

    Rectangle undoButton = { 424.0f, buttonY, 54.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle redoButton = { 484.0f, buttonY, 54.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle clearButton = { 544.0f, buttonY, 56.0f, static_cast<float>(BUTTON_HEIGHT) };

    if (drawButton(newButton, "New", false) && canClick)
    {
        action = TopBarAction::New;
    }

    if (drawButton(openButton, "Open", false) && canClick)
    {
        action = TopBarAction::Open;
    }

    if (drawButton(saveButton, "Save", false) && canClick)
    {
        action = TopBarAction::Save;
    }

    if (drawButton(exportButton, "Export", false) && canClick)
    {
        action = TopBarAction::Export;
    }

    if (drawActionButton(undoButton, "Undo", false, editor.canUndo()) && canClick && editor.canUndo())
    {
        editor.undo();
    }

    if (drawActionButton(redoButton, "Redo", false, editor.canRedo()) && canClick && editor.canRedo())
    {
        editor.redo();
    }

    if (drawButton(clearButton, "Clear", false) && canClick)
    {
        editor.clearCanvas();
    }

    Rectangle fitButton = { bounds.width - 62.0f, buttonY, 52.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle zoomInButton = { fitButton.x - 40.0f, buttonY, 34.0f, static_cast<float>(BUTTON_HEIGHT) };
    Rectangle zoomOutButton = { zoomInButton.x - 40.0f, buttonY, 34.0f, static_cast<float>(BUTTON_HEIGHT) };

    const char* zoomLabel = TextFormat("%d%%", editor.getZoom() * 100);
    int zoomTextWidth = measureUiText(zoomLabel, UI_FONT_SIZE);
    int zoomTextX = static_cast<int>(zoomOutButton.x) - zoomTextWidth - 10;
    int zoomTextY = static_cast<int>((bounds.height - static_cast<float>(UI_FONT_SIZE)) / 2.0f);
    drawUiText(zoomLabel, zoomTextX, zoomTextY, UI_FONT_SIZE, THEME_TEXT_DIM);

    Vector2 areaCenter = {
        drawingArea.x + drawingArea.width / 2.0f,
        drawingArea.y + drawingArea.height / 2.0f
    };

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

    return action;
}

// Draws the left toolbar with tool buttons and brush size buttons.
void drawToolbar(Rectangle bounds, Editor& editor, bool canClick)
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

    drawUiText("TOOLS", PANEL_PADDING, static_cast<int>(currentY), 13, THEME_TEXT_DIM);
    currentY += 20.0f;

    Rectangle brushButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawIconToolButton(brushButton, "Brush", editor.getTool() == ToolType::Pencil, hasBrushIcon, brushIconTexture) && canClick)
    {
        editor.setTool(ToolType::Pencil);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + BUTTON_GAP);

    Rectangle eraserButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawIconToolButton(eraserButton, "Eraser", editor.getTool() == ToolType::Eraser, hasEraserIcon, eraserIconTexture) && canClick)
    {
        editor.setTool(ToolType::Eraser);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + BUTTON_GAP);

    Rectangle lineButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(lineButton, "Line", editor.getTool() == ToolType::Line) && canClick)
    {
        editor.setTool(ToolType::Line);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + BUTTON_GAP);

    Rectangle rectButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(rectButton, "Rect", editor.getTool() == ToolType::Rectangle) && canClick)
    {
        editor.setTool(ToolType::Rectangle);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + BUTTON_GAP);

    Rectangle ellipseButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(ellipseButton, "Ellipse", editor.getTool() == ToolType::Ellipse) && canClick)
    {
        editor.setTool(ToolType::Ellipse);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + BUTTON_GAP);

    Rectangle fillButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(fillButton, "Fill", editor.getTool() == ToolType::Fill) && canClick)
    {
        editor.setTool(ToolType::Fill);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + BUTTON_GAP);

    Rectangle pickerButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(pickerButton, "Picker", editor.getTool() == ToolType::Eyedropper) && canClick)
    {
        editor.setTool(ToolType::Eyedropper);
    }
    currentY += static_cast<float>(BUTTON_HEIGHT + PANEL_PADDING + 4);
    DrawRectangle(PANEL_PADDING, static_cast<int>(currentY - 7.0f), static_cast<int>(buttonWidth), 1, THEME_PANEL_BORDER);

    drawUiText("BRUSH", PANEL_PADDING, static_cast<int>(currentY), 13, THEME_TEXT_DIM);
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

    currentY += static_cast<float>(PANEL_PADDING - BUTTON_GAP + 4);
    DrawRectangle(PANEL_PADDING, static_cast<int>(currentY - 5.0f), static_cast<int>(buttonWidth), 1, THEME_PANEL_BORDER);
    drawUiText("SHAPE", PANEL_PADDING, static_cast<int>(currentY), 13, THEME_TEXT_DIM);
    currentY += 20.0f;

    Rectangle filledButton = { static_cast<float>(PANEL_PADDING), currentY, buttonWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(filledButton, "Filled", editor.getFilledShapes()) && canClick)
    {
        editor.toggleFilledShapes();
    }
}

// Draws one color preview box over a mini checkerboard.
static void drawColorSwatchBox(Rectangle bounds, Color color, const char* label)
{
    drawCheckerboard(
        static_cast<int>(bounds.x),
        static_cast<int>(bounds.y),
        static_cast<int>(bounds.width),
        static_cast<int>(bounds.height),
        SWATCH_CHECKER_SIZE
    );
    DrawRectangleRec(bounds, color);
    DrawRectangleLinesEx(bounds, 2.0f, THEME_ACCENT);
    drawUiText(label, static_cast<int>(bounds.x), static_cast<int>(bounds.y + bounds.height + 4.0f), 13, THEME_TEXT_DIM);
}

// Draws one RGBA channel slider and updates value while dragged.
static void drawChannelSlider(Rectangle bounds, const char* label, unsigned char& value, Color fillColor, int sliderId, int& activeSlider, bool canInteract)
{
    drawUiText(label, static_cast<int>(bounds.x), static_cast<int>(bounds.y + 4.0f), UI_FONT_SIZE, THEME_TEXT);

    Rectangle track = { bounds.x + 22.0f, bounds.y + 4.0f, bounds.width - 66.0f, 16.0f };
    Vector2 mousePosition = GetMousePosition();

    if (canInteract && activeSlider == -1 && CheckCollisionPointRec(mousePosition, track) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        activeSlider = sliderId;
    }

    if (activeSlider == sliderId)
    {
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            activeSlider = -1;
        }
        else
        {
            float ratio = (mousePosition.x - track.x) / track.width;
            if (ratio < 0.0f)
            {
                ratio = 0.0f;
            }
            if (ratio > 1.0f)
            {
                ratio = 1.0f;
            }
            value = static_cast<unsigned char>(round(ratio * 255.0f));
        }
    }

    DrawRectangleRounded(track, 0.5f, 6, THEME_BUTTON);
    float filledWidth = (static_cast<float>(value) / 255.0f) * track.width;
    if (filledWidth > 0.0f)
    {
        DrawRectangleRounded(Rectangle{ track.x, track.y, filledWidth, track.height }, 0.5f, 6, fillColor);
    }
    DrawRectangleRoundedLinesEx(track, 0.5f, 6, 1.0f, THEME_PANEL_BORDER);
    DrawCircle(static_cast<int>(track.x + filledWidth), static_cast<int>(track.y + track.height / 2.0f), 7.0f, THEME_TEXT);

    drawUiText(TextFormat("%d", value), static_cast<int>(track.x + track.width + 8.0f), static_cast<int>(bounds.y + 4.0f), UI_FONT_SIZE, THEME_TEXT);
}

// Draws the 4x4 palette grid and applies left/right clicks to primary/secondary colors.
static void drawPaletteGrid(float startX, float startY, float panelInnerWidth, Editor& editor, bool canInteract)
{
    float gap = 6.0f;
    float swatchWidth = (panelInnerWidth - gap * static_cast<float>(PALETTE_COLUMNS - 1)) / static_cast<float>(PALETTE_COLUMNS);
    Vector2 mousePosition = GetMousePosition();

    for (int i = 0; i < PALETTE_COUNT; i++)
    {
        int row = i / PALETTE_COLUMNS;
        int col = i % PALETTE_COLUMNS;
        Rectangle swatch = {
            startX + static_cast<float>(col) * (swatchWidth + gap),
            startY + static_cast<float>(row) * (PALETTE_ROW_HEIGHT + gap),
            swatchWidth,
            PALETTE_ROW_HEIGHT
        };

        Color swatchColor = PALETTE_COLORS[i];
        DrawRectangleRounded(swatch, 0.18f, 6, swatchColor);

        Color borderColor = THEME_PANEL_BORDER;
        float borderWidth = 1.0f;
        if (sameColor(swatchColor, editor.getPrimaryColor()))
        {
            borderColor = THEME_ACCENT;
            borderWidth = 2.0f;
        }
        else if (sameColor(swatchColor, editor.getSecondaryColor()))
        {
            borderColor = THEME_TEXT;
            borderWidth = 2.0f;
        }

        DrawRectangleRoundedLinesEx(swatch, 0.18f, 6, borderWidth, borderColor);

        if (canInteract && CheckCollisionPointRec(mousePosition, swatch))
        {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                editor.setPrimaryColor(swatchColor);
            }
            else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
            {
                editor.setSecondaryColor(swatchColor);
            }
        }
    }
}

// Draws the right color panel with active swatches, swap button, palette, and sliders.
void drawColorPanel(Rectangle bounds, Editor& editor, int& activeSlider, bool canInteract)
{
    DrawRectangleRec(bounds, THEME_PANEL);
    DrawRectangle(static_cast<int>(bounds.x), static_cast<int>(bounds.y), 1, static_cast<int>(bounds.height), THEME_PANEL_BORDER);

    float startX = bounds.x + static_cast<float>(PANEL_PADDING);
    float innerWidth = bounds.width - static_cast<float>(PANEL_PADDING * 2);
    float currentY = bounds.y + static_cast<float>(PANEL_PADDING);

    drawUiText("COLORS", static_cast<int>(startX), static_cast<int>(currentY), 13, THEME_TEXT_DIM);
    currentY += 18.0f;

    drawColorSwatchBox(Rectangle{ startX, currentY, 48.0f, 38.0f }, editor.getPrimaryColor(), "Primary");
    drawColorSwatchBox(Rectangle{ startX + 60.0f, currentY, 48.0f, 38.0f }, editor.getSecondaryColor(), "Second");

    Rectangle swapButton = { startX + 124.0f, currentY + 4.0f, innerWidth - 124.0f, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(swapButton, "Swap (X)", false) && canInteract && activeSlider == -1)
    {
        editor.swapColors();
    }

    currentY += 62.0f;
    DrawRectangle(static_cast<int>(startX), static_cast<int>(currentY - 5.0f), static_cast<int>(innerWidth), 1, THEME_PANEL_BORDER);
    drawUiText("PALETTE (L: Primary / R: Second)", static_cast<int>(startX), static_cast<int>(currentY), 13, THEME_TEXT_DIM);
    currentY += 18.0f;

    drawPaletteGrid(startX, currentY, innerWidth, editor, canInteract && activeSlider == -1);
    currentY += (PALETTE_ROW_HEIGHT + 6.0f) * 4.0f + 10.0f;

    DrawRectangle(static_cast<int>(startX), static_cast<int>(currentY - 6.0f), static_cast<int>(innerWidth), 1, THEME_PANEL_BORDER);
    drawUiText("PRIMARY RGBA", static_cast<int>(startX), static_cast<int>(currentY), 13, THEME_TEXT_DIM);
    currentY += 18.0f;

    Color edited = editor.getPrimaryColor();
    drawChannelSlider(Rectangle{ startX, currentY, innerWidth, SLIDER_HEIGHT }, "R", edited.r, Color{ 210, 65, 65, 255 }, 0, activeSlider, canInteract);
    currentY += SLIDER_HEIGHT + 4.0f;
    drawChannelSlider(Rectangle{ startX, currentY, innerWidth, SLIDER_HEIGHT }, "G", edited.g, Color{ 70, 185, 95, 255 }, 1, activeSlider, canInteract);
    currentY += SLIDER_HEIGHT + 4.0f;
    drawChannelSlider(Rectangle{ startX, currentY, innerWidth, SLIDER_HEIGHT }, "B", edited.b, Color{ 75, 140, 230, 255 }, 2, activeSlider, canInteract);
    currentY += SLIDER_HEIGHT + 4.0f;
    drawChannelSlider(Rectangle{ startX, currentY, innerWidth, SLIDER_HEIGHT }, "A", edited.a, Color{ 195, 200, 215, 255 }, 3, activeSlider, canInteract);
    editor.setPrimaryColor(edited);

    currentY += SLIDER_HEIGHT + 14.0f;
    DrawRectangle(static_cast<int>(startX), static_cast<int>(currentY - 6.0f), static_cast<int>(innerWidth), 1, THEME_PANEL_BORDER);
    drawUiText("VIEW", static_cast<int>(startX), static_cast<int>(currentY), 13, THEME_TEXT_DIM);
    currentY += 18.0f;

    Rectangle gridButton = { startX, currentY, innerWidth, static_cast<float>(BUTTON_HEIGHT) };
    if (drawButton(gridButton, "Pixel Grid (G)", editor.getGridVisible()) && canInteract && activeSlider == -1)
    {
        editor.toggleGrid();
    }
}

// Returns a display label for the currently selected tool.
static const char* toolDisplayName(const Editor& editor)
{
    ToolType tool = editor.getTool();
    if (tool == ToolType::Pencil)
    {
        return "Brush";
    }
    if (tool == ToolType::Eraser)
    {
        return "Eraser";
    }
    if (tool == ToolType::Line)
    {
        return "Line";
    }
    if (tool == ToolType::Rectangle)
    {
        if (editor.getFilledShapes())
        {
            return "Rect (Filled)";
        }
        return "Rect";
    }
    if (tool == ToolType::Ellipse)
    {
        if (editor.getFilledShapes())
        {
            return "Ellipse (Filled)";
        }
        return "Ellipse";
    }
    if (tool == ToolType::Fill)
    {
        return "Fill";
    }
    return "Picker";
}

// Draws the bottom status bar showing cursor coordinates, size, zoom, tool, and save state.
void drawStatusBar(Rectangle bounds, const Editor& editor, Point hoveredPixel, bool hasHoveredPixel)
{
    DrawRectangleRec(bounds, THEME_PANEL);
    DrawRectangle(0, static_cast<int>(bounds.y), static_cast<int>(bounds.width), 1, THEME_PANEL_BORDER);

    int textY = static_cast<int>(bounds.y + 6.0f);
    const Canvas& visibleCanvas = editor.getVisibleCanvas();
    const char* coordText = "X: --  Y: --";
    if (hasHoveredPixel)
    {
        coordText = TextFormat("X: %d  Y: %d", hoveredPixel.x, hoveredPixel.y);
    }

    const char* leftInfo = TextFormat(
        "%s  |  %dx%d  |  %d%%  |  %s  |  Brush: %d px",
        coordText,
        visibleCanvas.getWidth(),
        visibleCanvas.getHeight(),
        editor.getZoom() * 100,
        toolDisplayName(editor),
        editor.getBrushSize()
    );
    drawUiText(leftInfo, PANEL_PADDING + 4, textY, 15, THEME_TEXT_DIM);

    const char* projectLabel = "Untitled";
    if (!editor.getProjectName().empty())
    {
        projectLabel = editor.getProjectName().c_str();
    }

    const char* saveState = "Saved";
    Color stateColor = { 110, 200, 140, 255 };
    if (editor.hasUnsaved())
    {
        saveState = "Unsaved changes";
        stateColor = Color{ 240, 175, 80, 255 };
    }
    const char* rightInfo = TextFormat("%s  -  %s", projectLabel, saveState);
    int rightWidth = measureUiText(rightInfo, 15);
    drawUiText(rightInfo, static_cast<int>(bounds.width) - rightWidth - PANEL_PADDING - 4, textY, 15, stateColor);
}

// Draws the fading toast banner near the bottom of the window.
void drawToast(Toast& toast)
{
    if (toast.secondsLeft <= 0.0f || toast.message.empty())
    {
        return;
    }

    toast.secondsLeft -= GetFrameTime();
    if (toast.secondsLeft < 0.0f)
    {
        toast.secondsLeft = 0.0f;
    }

    int textWidth = measureUiText(toast.message.c_str(), UI_FONT_SIZE);
    float boxWidth = static_cast<float>(textWidth + 28);
    float boxHeight = 34.0f;
    Rectangle box = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) / 2.0f,
        static_cast<float>(GetScreenHeight()) - boxHeight - 38.0f,
        boxWidth,
        boxHeight
    };

    Color border = THEME_ACCENT;
    if (toast.isError)
    {
        border = Color{ 230, 85, 85, 255 };
    }

    DrawRectangleRounded(box, 0.25f, 6, THEME_PANEL);
    DrawRectangleRoundedLinesEx(box, 0.25f, 6, 2.0f, border);
    drawUiText(toast.message.c_str(), static_cast<int>(box.x + 14.0f), static_cast<int>(box.y + 9.0f), UI_FONT_SIZE, THEME_TEXT);
}
