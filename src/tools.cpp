#include <cstdlib>

#include "tools.h"

using namespace std;

// Paints a square brush centered on the given pixel.
void drawPencil(Canvas& canvas, Point center, Color color, int brushSize)
{
    int left = center.x - brushSize / 2;
    int top = center.y - brushSize / 2;

    for (int offsetY = 0; offsetY < brushSize; offsetY++)
    {
        for (int offsetX = 0; offsetX < brushSize; offsetX++)
        {
            canvas.setPixel(left + offsetX, top + offsetY, color);
        }
    }
}

// Draws a connected line between two pixels using Bresenham's algorithm.
void drawLine(Canvas& canvas, Point start, Point end, Color color, int brushSize)
{
    int currentX = start.x;
    int currentY = start.y;
    int dx = abs(end.x - start.x);
    int dy = abs(end.y - start.y);

    int stepX = 1;
    if (start.x > end.x)
    {
        stepX = -1;
    }

    int stepY = 1;
    if (start.y > end.y)
    {
        stepY = -1;
    }

    int error = dx - dy;

    while (true)
    {
        drawPencil(canvas, Point{ currentX, currentY }, color, brushSize);

        if (currentX == end.x && currentY == end.y)
        {
            break;
        }

        int doubleError = 2 * error;

        if (doubleError > -dy)
        {
            error -= dy;
            currentX += stepX;
        }

        if (doubleError < dx)
        {
            error += dx;
            currentY += stepY;
        }
    }
}

// Returns the color at the given pixel (or BLANK if outside the canvas).
Color pickColor(const Canvas& canvas, Point pixel)
{
    return canvas.getPixel(pixel.x, pixel.y);
}
