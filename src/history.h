// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#pragma once

#include <vector>

#include "canvas.h"

using namespace std;

const int MAX_HISTORY_STEPS = 50;

// Stores whole-canvas snapshots to support Undo and Redo.
class History
{
public:
    void beginAction(const Canvas& canvas);
    bool endAction(const Canvas& canvas);

    bool undo(Canvas& canvas);
    bool redo(Canvas& canvas);
    void reset();

    bool canUndo() const;
    bool canRedo() const;

private:
    vector<Color> beforeAction;
    vector<vector<Color>> undoStack;
    vector<vector<Color>> redoStack;
};
