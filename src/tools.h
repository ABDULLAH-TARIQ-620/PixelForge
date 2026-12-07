#pragma once

#include <raylib.h>

#include "canvas.h"

using namespace std;

// Paints a square brush centered on the given pixel.
void drawPencil(Canvas& canvas, Point center, Color color, int brushSize);

// Draws a connected line between two pixels using Bresenham's algorithm.
void drawLine(Canvas& canvas, Point start, Point end, Color color, int brushSize);

// Returns the color at the given pixel (or BLANK if outside the canvas).
Color pickColor(const Canvas& canvas, Point pixel);
