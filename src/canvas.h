// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#pragma once

#include <raylib.h>
#include <vector>

using namespace std;

// A position on the canvas, measured in whole pixels.
struct Point
{
    int x;
    int y;
};

// Returns true when two colors have the same red, green, blue, and alpha.
bool sameColor(Color first, Color second);

// Stores the pixel grid of a drawing and protects its edges.
class Canvas
{
public:
    Canvas(int newWidth, int newHeight);

    bool isInside(int x, int y) const;
    Color getPixel(int x, int y) const;
    void setPixel(int x, int y, Color color);

    int getWidth() const;
    int getHeight() const;

    const vector<Color>& getPixels() const;
    void setPixels(const vector<Color>& newPixels);

private:
    int width;
    int height;
    vector<Color> pixels;
};
