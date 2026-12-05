#pragma once

#include <raylib.h>

#include "canvas.h"

using namespace std;

// Fixed list of tools the user can select.
enum class ToolType
{
    Pencil,
    Eraser
};

const int ZOOM_LEVELS[] = { 1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20, 24, 32, 40, 48, 64 };
const int ZOOM_LEVEL_COUNT = 16;

const int BRUSH_SIZES[] = { 1, 2, 4, 8 };
const int BRUSH_SIZE_COUNT = 4;

// Holds the canvas, active tool, brush size, and camera view (zoom and pan).
class Editor
{
public:
    Editor();

    void beginStroke(Point pixel);
    void continueStroke(Point pixel);
    void endStroke();
    bool isDrawing() const;

    bool screenToCanvas(Vector2 screenPosition, Point& pixel) const;
    void zoomAt(Vector2 screenPosition, int direction);
    void pan(Vector2 movement);
    void fitToArea(Rectangle area);

    const Canvas& getVisibleCanvas() const;
    ToolType getTool() const;
    void setTool(ToolType tool);
    int getBrushSize() const;
    void setBrushSize(int brushWidth);
    void changeBrushSize(int direction);
    int getZoom() const;
    Vector2 getOrigin() const;

private:
    Color activeStrokeColor() const;

    Canvas canvas;
    ToolType currentTool;
    int brushSizeIndex;
    Color primaryColor;

    int zoomIndex;
    int zoom;
    Vector2 canvasOrigin;

    bool isStrokeActive;
    Point previousPixel;
};
