// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#pragma once

#include <raylib.h>
#include <string>

#include "canvas.h"
#include "history.h"

using namespace std;

// Fixed list of tools the user can select.
enum class ToolType
{
    Pencil,
    Eraser,
    Line,
    Rectangle,
    Ellipse,
    Fill,
    Eyedropper
};

const int ZOOM_LEVELS[] = { 1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20, 24, 32, 40, 48, 64 };
const int ZOOM_LEVEL_COUNT = 16;

const int BRUSH_SIZES[] = { 1, 2, 4, 8 };
const int BRUSH_SIZE_COUNT = 4;

// Holds the canvas, active tool, colors, brush size, and camera view.
class Editor
{
public:
    Editor();

    void newCanvas(int canvasWidth);
    void beginStroke(Point pixel, bool useSecondary);
    void continueStroke(Point pixel);
    void endStroke();
    void cancelShape();
    bool isDrawing() const;

    void clearCanvas();
    void undo();
    void redo();
    bool canUndo() const;
    bool canRedo() const;
    bool hasUnsaved() const;
    void setUnsaved(bool unsaved);

    bool saveProject(const string& name, string& errorMessage);
    bool openProject(const string& fileName, string& errorMessage);
    bool exportImage(const string& name, string& errorMessage);
    const string& getProjectName() const;
    const string& getProjectPath() const;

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
    bool getFilledShapes() const;
    void setFilledShapes(bool filled);
    void toggleFilledShapes();
    bool getGridVisible() const;
    void setGridVisible(bool visible);
    void toggleGrid();
    Color getPrimaryColor() const;
    void setPrimaryColor(Color color);
    Color getSecondaryColor() const;
    void setSecondaryColor(Color color);
    void swapColors();
    int getZoom() const;
    Vector2 getOrigin() const;

private:
    bool isShapeTool() const;
    Color activeStrokeColor() const;
    void applyEyedropper(Point pixel);
    void drawActiveShape(Canvas& target, Point endPixel) const;

    Canvas canvas;
    Canvas previewCanvas;
    History history;
    ToolType currentTool;
    int brushSizeIndex;
    bool isFilledShapes;
    bool isGridVisible;
    bool hasUnsavedChanges;
    Color primaryColor;
    Color secondaryColor;

    int zoomIndex;
    int zoom;
    Vector2 canvasOrigin;

    bool isStrokeActive;
    bool isShapePreviewActive;
    bool strokeUsesSecondary;
    Point previousPixel;
    Point shapeStart;
    string currentProjectName;
    string currentProjectPath;
};
