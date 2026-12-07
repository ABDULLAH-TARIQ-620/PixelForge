#pragma once

#include <raylib.h>

using namespace std;

const int TOOLBAR_WIDTH = 88;
const int COLOR_PANEL_WIDTH = 280;
const int TOP_BAR_HEIGHT = 56;
const int STATUS_BAR_HEIGHT = 28;

const int PANEL_PADDING = 10;
const int BUTTON_GAP = 8;
const int BUTTON_HEIGHT = 34;
const int UI_FONT_SIZE = 15;
const int TITLE_FONT_SIZE = 20;
const int CHECKER_SIZE = 16;

const Color THEME_BG = { 26, 27, 34, 255 };
const Color THEME_PANEL = { 38, 40, 50, 255 };
const Color THEME_PANEL_BORDER = { 62, 65, 80, 255 };
const Color THEME_BUTTON = { 54, 57, 71, 255 };
const Color THEME_BUTTON_HOVER = { 70, 74, 92, 255 };
const Color THEME_BUTTON_ACTIVE = {  130, 85, 195, 255  };
const Color THEME_ACCENT = { 120, 170, 255, 255 };
const Color THEME_TEXT = { 235, 237, 244, 255 };
const Color THEME_TEXT_DIM = { 165, 170, 185, 255 };

const Color CHECKER_LIGHT = { 215, 215, 220, 255 };
const Color CHECKER_DARK = { 175, 175, 182, 255 };
const Color CANVAS_BORDER = { 95, 100, 118, 255 };

const int PALETTE_COUNT = 16;
const Color PALETTE_COLORS[PALETTE_COUNT] = {
    { 20, 20, 24, 255 },
    { 95, 98, 110, 255 },
    { 175, 178, 188, 255 },
    { 255, 255, 255, 255 },
    { 150, 35, 40, 255 },
    { 230, 65, 65, 255 },
    { 240, 145, 50, 255 },
    { 245, 215, 65, 255 },
    { 35, 115, 60, 255 },
    { 70, 190, 95, 255 },
    { 60, 195, 210, 255 },
    { 65, 130, 235, 255 },
    { 45, 65, 155, 255 },
    { 140, 75, 195, 255 },
    { 220, 85, 170, 255 },
    { 145, 95, 60, 255 }
};
