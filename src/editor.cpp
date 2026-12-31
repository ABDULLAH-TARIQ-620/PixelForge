// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include <cmath>

#include "editor.h"
#include "fileio.h"
#include "tools.h"

using namespace std;

const int INITIAL_CANVAS_SIZE = 64;
const int DEFAULT_ZOOM_INDEX = 6;
const float FIT_PADDING = 36.0f;
const Color DEFAULT_PRIMARY_COLOR = { 230, 65, 65, 255 };
const Color DEFAULT_SECONDARY_COLOR = { 255, 255, 255, 255 };

// Initializes a 64x64 canvas with default tools, colors, and zoom.
Editor::Editor()
    : canvas(INITIAL_CANVAS_SIZE, INITIAL_CANVAS_SIZE),
      previewCanvas(INITIAL_CANVAS_SIZE, INITIAL_CANVAS_SIZE)
{
    currentTool = ToolType::Pencil;
    brushSizeIndex = 0;
    isFilledShapes = false;
    isGridVisible = true;
    hasUnsavedChanges = false;
    primaryColor = DEFAULT_PRIMARY_COLOR;
    secondaryColor = DEFAULT_SECONDARY_COLOR;

    zoomIndex = DEFAULT_ZOOM_INDEX;
    zoom = ZOOM_LEVELS[zoomIndex];
    canvasOrigin = { 0.0f, 0.0f };

    isStrokeActive = false;
    isShapePreviewActive = false;
    strokeUsesSecondary = false;
    previousPixel = { 0, 0 };
    shapeStart = { 0, 0 };
}

// Replaces the current drawing with a blank square canvas of canvasWidth.
void Editor::newCanvas(int canvasWidth)
{
    if (canvasWidth != 16 && canvasWidth != 32 && canvasWidth != 64 && canvasWidth != 128)
    {
        canvasWidth = INITIAL_CANVAS_SIZE;
    }

    Canvas fresh(canvasWidth, canvasWidth);
    canvas = fresh;
    previewCanvas = fresh;
    history.reset();
    hasUnsavedChanges = false;
    isStrokeActive = false;
    isShapePreviewActive = false;
    currentProjectName.clear();
    currentProjectPath.clear();
}

// Returns true when the active tool drags a shape with live preview.
bool Editor::isShapeTool() const
{
    return currentTool == ToolType::Line
        || currentTool == ToolType::Rectangle
        || currentTool == ToolType::Ellipse;
}

// Returns the color painted by the active tool (BLANK when erasing).
Color Editor::activeStrokeColor() const
{
    if (currentTool == ToolType::Eraser)
    {
        return BLANK;
    }

    if (strokeUsesSecondary)
    {
        return secondaryColor;
    }

    return primaryColor;
}

// Picks the color under pixel into primary or secondary color.
void Editor::applyEyedropper(Point pixel)
{
    if (!canvas.isInside(pixel.x, pixel.y))
    {
        return;
    }

    Color sampled = pickColor(canvas, pixel);

    if (strokeUsesSecondary)
    {
        secondaryColor = sampled;
    }
    else
    {
        primaryColor = sampled;
    }
}

// Draws the currently selected shape onto target from shapeStart to endPixel.
void Editor::drawActiveShape(Canvas& target, Point endPixel) const
{
    Color color = activeStrokeColor();
    int brushSize = getBrushSize();

    if (currentTool == ToolType::Line)
    {
        drawLine(target, shapeStart, endPixel, color, brushSize);
    }
    else if (currentTool == ToolType::Rectangle)
    {
        drawRectangle(target, shapeStart, endPixel, color, brushSize, isFilledShapes);
    }
    else if (currentTool == ToolType::Ellipse)
    {
        drawEllipse(target, shapeStart, endPixel, color, brushSize, isFilledShapes);
    }
}

// Starts a mouse stroke, shape preview, or color pick at the given pixel.
void Editor::beginStroke(Point pixel, bool useSecondary)
{
    isStrokeActive = true;
    strokeUsesSecondary = useSecondary;
    previousPixel = pixel;

    if (currentTool == ToolType::Eyedropper)
    {
        applyEyedropper(pixel);
        return;
    }

    if (currentTool == ToolType::Fill)
    {
        history.beginAction(canvas);
        floodFill(canvas, pixel, activeStrokeColor());
        if (history.endAction(canvas))
        {
            hasUnsavedChanges = true;
        }
        return;
    }

    if (isShapeTool())
    {
        isShapePreviewActive = true;
        shapeStart = pixel;
        previewCanvas = canvas;
        drawActiveShape(previewCanvas, pixel);
        return;
    }

    history.beginAction(canvas);
    drawPencil(canvas, pixel, activeStrokeColor(), getBrushSize());
}

// Continues the active stroke or updates the shape preview.
void Editor::continueStroke(Point pixel)
{
    if (!isStrokeActive)
    {
        return;
    }

    if (currentTool == ToolType::Eyedropper)
    {
        applyEyedropper(pixel);
        return;
    }

    if (currentTool == ToolType::Fill)
    {
        return;
    }

    if (isShapePreviewActive)
    {
        previewCanvas = canvas;
        drawActiveShape(previewCanvas, pixel);
        return;
    }

    drawLine(canvas, previousPixel, pixel, activeStrokeColor(), getBrushSize());
    previousPixel = pixel;
}

// Ends the current stroke and commits any active shape preview to canvas.
void Editor::endStroke()
{
    if (!isStrokeActive)
    {
        return;
    }

    if (currentTool == ToolType::Eyedropper || currentTool == ToolType::Fill)
    {
        isStrokeActive = false;
        return;
    }

    if (isShapePreviewActive)
    {
        history.beginAction(canvas);
        canvas.setPixels(previewCanvas.getPixels());
        isShapePreviewActive = false;
        if (history.endAction(canvas))
        {
            hasUnsavedChanges = true;
        }
        isStrokeActive = false;
        return;
    }

    if (history.endAction(canvas))
    {
        hasUnsavedChanges = true;
    }

    isStrokeActive = false;
}

// Cancels a shape drag without changing the real canvas.
void Editor::cancelShape()
{
    if (isShapePreviewActive)
    {
        isShapePreviewActive = false;
        isStrokeActive = false;
    }
}

// Clears the entire canvas to BLANK and records an undo step.
void Editor::clearCanvas()
{
    history.beginAction(canvas);

    for (int y = 0; y < canvas.getHeight(); y++)
    {
        for (int x = 0; x < canvas.getWidth(); x++)
        {
            canvas.setPixel(x, y, BLANK);
        }
    }

    if (history.endAction(canvas))
    {
        hasUnsavedChanges = true;
    }
}

// Undoes the last canvas change.
void Editor::undo()
{
    if (history.undo(canvas))
    {
        hasUnsavedChanges = true;
    }
}

// Redoes the last undone canvas change.
void Editor::redo()
{
    if (history.redo(canvas))
    {
        hasUnsavedChanges = true;
    }
}

// Returns true when an undo step is available.
bool Editor::canUndo() const
{
    return history.canUndo();
}

// Returns true when a redo step is available.
bool Editor::canRedo() const
{
    return history.canRedo();
}

// Returns true when the drawing has unsaved modifications.
bool Editor::hasUnsaved() const
{
    return hasUnsavedChanges;
}

// Updates the unsaved modifications flag.
void Editor::setUnsaved(bool unsaved)
{
    hasUnsavedChanges = unsaved;
}

// Saves the current canvas to saves/name.pxf.
bool Editor::saveProject(const string& name, string& errorMessage)
{
    string path = "saves/" + name + ".pxf";
    if (!writeProjectFile(canvas, path, errorMessage))
    {
        return false;
    }

    currentProjectName = name;
    currentProjectPath = path;
    hasUnsavedChanges = false;
    return true;
}

// Opens saves/fileName and replaces the canvas only if validation succeeds.
bool Editor::openProject(const string& fileName, string& errorMessage)
{
    string path = "saves/" + fileName;
    Canvas loadedCanvas(1, 1);
    if (!readProjectFile(loadedCanvas, path, errorMessage))
    {
        return false;
    }

    canvas = loadedCanvas;
    previewCanvas = loadedCanvas;
    history.reset();
    hasUnsavedChanges = false;
    currentProjectPath = path;

    size_t dotPos = fileName.rfind('.');
    if (dotPos != string::npos)
    {
        currentProjectName = fileName.substr(0, dotPos);
    }
    else
    {
        currentProjectName = fileName;
    }

    return true;
}

// Exports the current canvas to exports/name.png.
bool Editor::exportImage(const string& name, string& errorMessage)
{
    string path = "exports/" + name + ".png";
    return writePngFile(canvas, path, errorMessage);
}

// Returns the active project name without folder or extension.
const string& Editor::getProjectName() const
{
    return currentProjectName;
}

// Returns the active project file path, or empty if untitled.
const string& Editor::getProjectPath() const
{
    return currentProjectPath;
}

// Returns true while the user is actively dragging a stroke or shape.
bool Editor::isDrawing() const
{
    return isStrokeActive;
}

// Converts a window mouse position into a canvas pixel and reports if inside.
bool Editor::screenToCanvas(Vector2 screenPosition, Point& pixel) const
{
    float zoomAmount = static_cast<float>(zoom);
    float localX = (screenPosition.x - canvasOrigin.x) / zoomAmount;
    float localY = (screenPosition.y - canvasOrigin.y) / zoomAmount;

    pixel.x = static_cast<int>(floor(localX));
    pixel.y = static_cast<int>(floor(localY));

    return canvas.isInside(pixel.x, pixel.y);
}

// Zooms in (direction = 1) or out (direction = -1) around the mouse pointer.
void Editor::zoomAt(Vector2 screenPosition, int direction)
{
    int newIndex = zoomIndex + direction;

    if (newIndex < 0 || newIndex >= ZOOM_LEVEL_COUNT)
    {
        return;
    }

    float ratio = static_cast<float>(ZOOM_LEVELS[newIndex]) / static_cast<float>(zoom);
    float distanceX = screenPosition.x - canvasOrigin.x;
    float distanceY = screenPosition.y - canvasOrigin.y;

    canvasOrigin.x = floor(screenPosition.x - distanceX * ratio);
    canvasOrigin.y = floor(screenPosition.y - distanceY * ratio);

    zoomIndex = newIndex;
    zoom = ZOOM_LEVELS[zoomIndex];
}

// Moves the canvas view by the given screen-pixel offset.
void Editor::pan(Vector2 movement)
{
    canvasOrigin.x += movement.x;
    canvasOrigin.y += movement.y;
}

// Picks the largest zoom that fits inside area and centers the canvas there.
void Editor::fitToArea(Rectangle area)
{
    float availableWidth = area.width - 2.0f * FIT_PADDING;
    float availableHeight = area.height - 2.0f * FIT_PADDING;
    int bestIndex = 0;

    for (int i = 0; i < ZOOM_LEVEL_COUNT; i++)
    {
        int candidate = ZOOM_LEVELS[i];
        float fittedWidth = static_cast<float>(canvas.getWidth() * candidate);
        float fittedHeight = static_cast<float>(canvas.getHeight() * candidate);

        if (fittedWidth <= availableWidth && fittedHeight <= availableHeight)
        {
            bestIndex = i;
        }
    }

    zoomIndex = bestIndex;
    zoom = ZOOM_LEVELS[zoomIndex];

    float totalWidth = static_cast<float>(canvas.getWidth() * zoom);
    float totalHeight = static_cast<float>(canvas.getHeight() * zoom);

    canvasOrigin.x = floor(area.x + (area.width - totalWidth) / 2.0f);
    canvasOrigin.y = floor(area.y + (area.height - totalHeight) / 2.0f);
}

// Returns the preview canvas during a shape drag, or the real canvas otherwise.
const Canvas& Editor::getVisibleCanvas() const
{
    if (isShapePreviewActive)
    {
        return previewCanvas;
    }

    return canvas;
}

// Returns the currently selected tool.
ToolType Editor::getTool() const
{
    return currentTool;
}

// Selects a different tool.
void Editor::setTool(ToolType tool)
{
    currentTool = tool;
}

// Returns the current brush width in canvas pixels.
int Editor::getBrushSize() const
{
    return BRUSH_SIZES[brushSizeIndex];
}

// Selects the matching brush width if it exists in BRUSH_SIZES.
void Editor::setBrushSize(int brushWidth)
{
    for (int i = 0; i < BRUSH_SIZE_COUNT; i++)
    {
        if (BRUSH_SIZES[i] == brushWidth)
        {
            brushSizeIndex = i;
            return;
        }
    }
}

// Steps the brush size down (direction = -1) or up (direction = 1).
void Editor::changeBrushSize(int direction)
{
    int nextIndex = brushSizeIndex + direction;

    if (nextIndex < 0 || nextIndex >= BRUSH_SIZE_COUNT)
    {
        return;
    }

    brushSizeIndex = nextIndex;
}

// Returns true when rectangles and ellipses should be drawn filled.
bool Editor::getFilledShapes() const
{
    return isFilledShapes;
}

// Sets whether rectangles and ellipses are drawn filled.
void Editor::setFilledShapes(bool filled)
{
    isFilledShapes = filled;
}

// Switches shapes between outline and filled mode.
void Editor::toggleFilledShapes()
{
    isFilledShapes = !isFilledShapes;
}

// Returns true when the pixel grid overlay is turned on.
bool Editor::getGridVisible() const
{
    return isGridVisible;
}

// Shows or hides the pixel grid overlay.
void Editor::setGridVisible(bool visible)
{
    isGridVisible = visible;
}

// Toggles the pixel grid overlay on or off.
void Editor::toggleGrid()
{
    isGridVisible = !isGridVisible;
}

// Returns the primary drawing color.
Color Editor::getPrimaryColor() const
{
    return primaryColor;
}

// Sets the primary drawing color.
void Editor::setPrimaryColor(Color color)
{
    primaryColor = color;
}

// Returns the secondary (right-click) drawing color.
Color Editor::getSecondaryColor() const
{
    return secondaryColor;
}

// Sets the secondary (right-click) drawing color.
void Editor::setSecondaryColor(Color color)
{
    secondaryColor = color;
}

// Swaps the primary and secondary colors.
void Editor::swapColors()
{
    Color saved = primaryColor;
    primaryColor = secondaryColor;
    secondaryColor = saved;
}

// Returns how many screen pixels wide one canvas pixel currently is.
int Editor::getZoom() const
{
    return zoom;
}

// Returns the screen position of the canvas top-left corner.
Vector2 Editor::getOrigin() const
{
    return canvasOrigin;
}
