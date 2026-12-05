#include <cmath>

#include "editor.h"
#include "tools.h"

using namespace std;

const int INITIAL_CANVAS_SIZE = 64;
const int DEFAULT_ZOOM_INDEX = 6;
const float FIT_PADDING = 36.0f;
const Color DEFAULT_PRIMARY_COLOR = { 230, 65, 65, 255 };

// Initializes a 64x64 canvas with the pencil tool and default zoom.
Editor::Editor()
    : canvas(INITIAL_CANVAS_SIZE, INITIAL_CANVAS_SIZE)
{
    currentTool = ToolType::Pencil;
    brushSizeIndex = 0;
    primaryColor = DEFAULT_PRIMARY_COLOR;

    zoomIndex = DEFAULT_ZOOM_INDEX;
    zoom = ZOOM_LEVELS[zoomIndex];
    canvasOrigin = { 0.0f, 0.0f };

    isStrokeActive = false;
    previousPixel = { 0, 0 };
}

// Returns the color painted by the active tool (BLANK when erasing).
Color Editor::activeStrokeColor() const
{
    if (currentTool == ToolType::Eraser)
    {
        return BLANK;
    }

    return primaryColor;
}

// Starts a mouse stroke at the given canvas pixel.
void Editor::beginStroke(Point pixel)
{
    isStrokeActive = true;
    drawPencil(canvas, pixel, activeStrokeColor(), getBrushSize());
    previousPixel = pixel;
}

// Continues the active stroke by drawing a line from the previous pixel.
void Editor::continueStroke(Point pixel)
{
    if (!isStrokeActive)
    {
        return;
    }

    drawLine(canvas, previousPixel, pixel, activeStrokeColor(), getBrushSize());
    previousPixel = pixel;
}

// Ends the current mouse stroke.
void Editor::endStroke()
{
    isStrokeActive = false;
}

// Returns true while the user is actively dragging a stroke.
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

// Returns the canvas that should currently be shown on screen.
const Canvas& Editor::getVisibleCanvas() const
{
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
