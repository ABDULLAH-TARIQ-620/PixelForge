#pragma once

#include <raylib.h>

#include "editor.h"

using namespace std;

// Draws one button and returns true on the frame the user clicks it.
bool drawButton(Rectangle bounds, const char* label, bool isSelected);

// Draws the top bar with the app title and view zoom controls.
void drawTopBar(Rectangle bounds, Editor& editor, Rectangle drawingArea);

// Draws the left toolbar with tool buttons and brush size buttons.
void drawToolbar(Rectangle bounds, Editor& editor);
