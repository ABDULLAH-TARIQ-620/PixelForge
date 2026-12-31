// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include "history.h"

using namespace std;

// Returns true if two pixel lists have the exact same colors.
static bool samePixels(const vector<Color>& first, const vector<Color>& second)
{
    if (first.size() != second.size())
    {
        return false;
    }

    for (size_t i = 0; i < first.size(); i++)
    {
        if (!sameColor(first[i], second[i]))
        {
            return false;
        }
    }

    return true;
}

// Saves the current pixels before an edit begins.
void History::beginAction(const Canvas& canvas)
{
    beforeAction = canvas.getPixels();
}

// Compares the edited canvas with beforeAction and records an undo step if changed.
bool History::endAction(const Canvas& canvas)
{
    if (beforeAction.empty())
    {
        return false;
    }

    if (samePixels(beforeAction, canvas.getPixels()))
    {
        beforeAction.clear();
        return false;
    }

    undoStack.push_back(beforeAction);
    if (static_cast<int>(undoStack.size()) > MAX_HISTORY_STEPS)
    {
        undoStack.erase(undoStack.begin());
    }

    redoStack.clear();
    beforeAction.clear();
    return true;
}

// Restores the previous canvas snapshot and pushes the current one to redo.
bool History::undo(Canvas& canvas)
{
    if (undoStack.empty())
    {
        return false;
    }

    redoStack.push_back(canvas.getPixels());
    canvas.setPixels(undoStack.back());
    undoStack.pop_back();
    return true;
}

// Re-applies the last undone snapshot and pushes the current one to undo.
bool History::redo(Canvas& canvas)
{
    if (redoStack.empty())
    {
        return false;
    }

    undoStack.push_back(canvas.getPixels());
    canvas.setPixels(redoStack.back());
    redoStack.pop_back();
    return true;
}

// Clears all saved undo and redo snapshots.
void History::reset()
{
    beforeAction.clear();
    undoStack.clear();
    redoStack.clear();
}

// Returns true when at least one undo step is available.
bool History::canUndo() const
{
    return !undoStack.empty();
}

// Returns true when at least one redo step is available.
bool History::canRedo() const
{
    return !redoStack.empty();
}
