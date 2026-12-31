// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#pragma once

#include <raylib.h>

#include "dialogs.h"
#include "editor.h"

using namespace std;

// Coordinates layout, input, textures, and rendering for PixelForge.
class App
{
public:
    App();

    bool shouldQuit() const;
    void frame();
    void unload();

private:
    Rectangle computeDrawingArea() const;
    void syncTextureSize(Rectangle drawingArea);
    void triggerSave(bool forceAskName);
    void handleCtrlShortcuts(bool isShiftDown);
    void handleShortcuts(Rectangle drawingArea);
    void handleKeyboardPan();
    void handleCanvasInput(Rectangle drawingArea);
    void drawWorkspaceBackground(Rectangle drawingArea) const;
    void drawCanvasArea(Rectangle drawingArea, Point hoveredPixel, bool hasHoveredPixel) const;
    void drawGrid(int originX, int originY, int width, int height, int zoom) const;
    void drawHoverCursor(int originX, int originY, int zoom, Point hoveredPixel) const;

    Editor editor;
    Dialogs dialogs;
    Toast toast;
    Texture2D canvasTexture;
    int textureWidth;
    int textureHeight;

    int activeSlider;
    int activeMouseButton;
    bool wantsToQuit;
    bool wasCloseDown;
    bool needsViewFit;
    bool isCustomCursorHidden;
};
