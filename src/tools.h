// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#pragma once

#include <raylib.h>

#include "canvas.h"

using namespace std;

// Paints a square brush centered on the given pixel.
void drawPencil(Canvas& canvas, Point center, Color color, int brushSize);

// Draws a connected line between two pixels using Bresenham's algorithm.
void drawLine(Canvas& canvas, Point start, Point end, Color color, int brushSize);

// Draws a rectangle outline or filled rectangle between start and end.
void drawRectangle(Canvas& canvas, Point start, Point end, Color color, int brushSize, bool filled);

// Draws an ellipse outline or filled ellipse fitting inside the dragged box.
void drawEllipse(Canvas& canvas, Point start, Point end, Color color, int brushSize, bool filled);

// Fills a connected region of matching pixels starting at start.
void floodFill(Canvas& canvas, Point start, Color newColor);

// Returns the color at the given pixel (or BLANK if outside the canvas).
Color pickColor(const Canvas& canvas, Point pixel);
