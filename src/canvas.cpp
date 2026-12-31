// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include "canvas.h"

using namespace std;

// Returns true when two colors have the same red, green, blue, and alpha.
bool sameColor(Color first, Color second)
{
    return first.r == second.r
        && first.g == second.g
        && first.b == second.b
        && first.a == second.a;
}

// Creates a blank canvas with the given width and height.
Canvas::Canvas(int newWidth, int newHeight)
{
    if (newWidth < 1)
    {
        newWidth = 1;
    }

    if (newHeight < 1)
    {
        newHeight = 1;
    }

    width = newWidth;
    height = newHeight;
    pixels.assign(width * height, BLANK);
}

// Returns true when (x, y) is inside the canvas boundaries.
bool Canvas::isInside(int x, int y) const
{
    return x >= 0 && x < width && y >= 0 && y < height;
}

// Returns the pixel color at (x, y), or BLANK if outside the canvas.
Color Canvas::getPixel(int x, int y) const
{
    if (!isInside(x, y))
    {
        return BLANK;
    }

    int index = y * width + x;
    return pixels[index];
}

// Sets the pixel color at (x, y), ignoring positions outside the canvas.
void Canvas::setPixel(int x, int y, Color color)
{
    if (!isInside(x, y))
    {
        return;
    }

    if (color.a == 0)
    {
        color = BLANK;
    }

    int index = y * width + x;
    pixels[index] = color;
}

// Returns the canvas width in pixels.
int Canvas::getWidth() const
{
    return width;
}

// Returns the canvas height in pixels.
int Canvas::getHeight() const
{
    return height;
}

// Returns a read-only reference to all pixels in row-major order.
const vector<Color>& Canvas::getPixels() const
{
    return pixels;
}

// Replaces all pixels when the new list has the exact expected length.
void Canvas::setPixels(const vector<Color>& newPixels)
{
    if (static_cast<int>(newPixels.size()) != width * height)
    {
        return;
    }

    pixels = newPixels;
}
