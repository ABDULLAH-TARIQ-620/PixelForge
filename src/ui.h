#pragma once

#include <raylib.h>

#include "editor.h"

using namespace std;

// Draws a checkerboard inside the given rectangle using squareSize tiles.
void drawCheckerboard(int originX, int originY, int areaWidth, int areaHeight, int squareSize);

// Draws one button and returns true on the frame the user clicks it.
bool drawButton(Rectangle bounds, const char* label, bool isSelected);

// Draws the top bar with the app title and view zoom controls.
void drawTopBar(Rectangle bounds, Editor& editor, Rectangle drawingArea, bool canClick);

// Draws the left toolbar with tool buttons and brush size buttons.
void drawToolbar(Rectangle bounds, Editor& editor, bool canClick);

// Draws the right color panel with swatches, palette, and RGBA sliders.
void drawColorPanel(Rectangle bounds, Editor& editor, int& activeSlider, bool canInteract);
