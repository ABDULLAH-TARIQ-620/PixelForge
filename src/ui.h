// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#pragma once

#include <raylib.h>

#include "dialogs.h"
#include "editor.h"

using namespace std;

// Actions triggered by clicking the Top Bar file buttons.
enum class TopBarAction
{
    None,
    New,
    Open,
    Save,
    Export
};

// Loads the smooth UI font and custom brush sprite icon.
void initUiTheme();

// Releases the loaded UI font and brush icon texture before closing.
void unloadUiTheme();

// Draws smooth UI text using the loaded rounded font.
void drawUiText(const char* text, int x, int y, int fontSize, Color color);

// Measures text width in pixels for the loaded UI font.
int measureUiText(const char* text, int fontSize);

// Returns true when a custom sprite cursor is loaded for the given tool.
bool hasToolCursorSprite(ToolType tool);

// Draws the custom brush or eraser sprite centered at its tip on mousePosition.
void drawToolCursorSprite(ToolType tool, Vector2 mousePosition);

// Draws a checkerboard inside the given rectangle using squareSize tiles.
void drawCheckerboard(int originX, int originY, int areaWidth, int areaHeight, int squareSize);

// Draws one button and returns true on the frame the user clicks it.
bool drawButton(Rectangle bounds, const char* label, bool isSelected);

// Draws one button that can appear dimmed when disabled.
bool drawActionButton(Rectangle bounds, const char* label, bool isSelected, bool isEnabled);

// Draws the top bar with logo sprite, file, history, and view zoom controls.
TopBarAction drawTopBar(Rectangle bounds, Editor& editor, Rectangle drawingArea, bool canClick);

// Draws the left toolbar with tool buttons, brush sizes, and shape fill toggle.
void drawToolbar(Rectangle bounds, Editor& editor, bool canClick);

// Draws the right color panel with swatches, palette, RGBA sliders, and grid toggle.
void drawColorPanel(Rectangle bounds, Editor& editor, int& activeSlider, bool canInteract);

// Draws the bottom status bar showing cursor coordinates, size, zoom, tool, and save state.
void drawStatusBar(Rectangle bounds, const Editor& editor, Point hoveredPixel, bool hasHoveredPixel);

// Draws the fading toast banner near the bottom of the window.
void drawToast(Toast& toast);
