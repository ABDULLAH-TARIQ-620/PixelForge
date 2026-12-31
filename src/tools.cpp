// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include <cstdlib>
#include <queue>

#include "tools.h"

using namespace std;

// Orders two corner points into left, top, right, and bottom edges.
static void orderBox(Point start, Point end, int& left, int& top, int& right, int& bottom)
{
    left = start.x;
    right = end.x;
    if (left > right)
    {
        int saved = left;
        left = right;
        right = saved;
    }

    top = start.y;
    bottom = end.y;
    if (top > bottom)
    {
        int saved = top;
        top = bottom;
        bottom = saved;
    }
}

// Returns true if the pixel's center is inside the oval that fits the box.
static bool isInsideEllipse(int x, int y, int left, int top, int right, int bottom)
{
    if (x < left || x > right || y < top || y > bottom)
    {
        return false;
    }

    long long boxWidth = static_cast<long long>(right - left + 1);
    long long boxHeight = static_cast<long long>(bottom - top + 1);

    // Twice the distance from the box center to the pixel center.
    long long dx = 2 * static_cast<long long>(x - left) + 1 - boxWidth;
    long long dy = 2 * static_cast<long long>(y - top) + 1 - boxHeight;

    long long sideways = dx * dx * boxHeight * boxHeight;
    long long upDown = dy * dy * boxWidth * boxWidth;
    long long limit = boxWidth * boxWidth * boxHeight * boxHeight;

    return sideways + upDown <= limit;
}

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

// Draws a rectangle outline or filled rectangle between start and end.
void drawRectangle(Canvas& canvas, Point start, Point end, Color color, int brushSize, bool filled)
{
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;
    orderBox(start, end, left, top, right, bottom);

    if (filled)
    {
        for (int y = top; y <= bottom; y++)
        {
            for (int x = left; x <= right; x++)
            {
                canvas.setPixel(x, y, color);
            }
        }
        return;
    }

    drawLine(canvas, Point{ left, top }, Point{ right, top }, color, brushSize);
    drawLine(canvas, Point{ left, bottom }, Point{ right, bottom }, color, brushSize);
    drawLine(canvas, Point{ left, top }, Point{ left, bottom }, color, brushSize);
    drawLine(canvas, Point{ right, top }, Point{ right, bottom }, color, brushSize);
}

// Draws an ellipse outline or filled ellipse fitting inside the dragged box.
void drawEllipse(Canvas& canvas, Point start, Point end, Color color, int brushSize, bool filled)
{
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;
    orderBox(start, end, left, top, right, bottom);

    for (int y = top; y <= bottom; y++)
    {
        for (int x = left; x <= right; x++)
        {
            if (!isInsideEllipse(x, y, left, top, right, bottom))
            {
                continue;
            }

            if (filled)
            {
                canvas.setPixel(x, y, color);
                continue;
            }

            bool hasOutsideNeighbor = !isInsideEllipse(x - 1, y, left, top, right, bottom)
                || !isInsideEllipse(x + 1, y, left, top, right, bottom)
                || !isInsideEllipse(x, y - 1, left, top, right, bottom)
                || !isInsideEllipse(x, y + 1, left, top, right, bottom);

            if (hasOutsideNeighbor)
            {
                drawPencil(canvas, Point{ x, y }, color, brushSize);
            }
        }
    }
}

// Fills a connected region of matching pixels starting at start.
void floodFill(Canvas& canvas, Point start, Color newColor)
{
    if (!canvas.isInside(start.x, start.y))
    {
        return;
    }

    if (newColor.a == 0)
    {
        newColor = BLANK;
    }

    Color oldColor = canvas.getPixel(start.x, start.y);
    if (sameColor(oldColor, newColor))
    {
        return;
    }

    queue<Point> waiting;
    canvas.setPixel(start.x, start.y, newColor);
    waiting.push(start);

    const int offsetX[4] = { 1, -1, 0, 0 };
    const int offsetY[4] = { 0, 0, 1, -1 };

    while (!waiting.empty())
    {
        Point current = waiting.front();
        waiting.pop();

        for (int i = 0; i < 4; i++)
        {
            int nextX = current.x + offsetX[i];
            int nextY = current.y + offsetY[i];

            if (canvas.isInside(nextX, nextY) && sameColor(canvas.getPixel(nextX, nextY), oldColor))
            {
                canvas.setPixel(nextX, nextY, newColor);
                waiting.push(Point{ nextX, nextY });
            }
        }
    }
}

// Returns the color at the given pixel (or BLANK if outside the canvas).
Color pickColor(const Canvas& canvas, Point pixel)
{
    return canvas.getPixel(pixel.x, pixel.y);
}
