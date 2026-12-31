// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#pragma once

#include <raylib.h>
#include <string>
#include <vector>

#include "editor.h"

using namespace std;

// Identifies which popup dialog is currently active.
enum class DialogMode
{
    None,
    SaveName,
    ExportName,
    OpenList,
    NewCanvasSize,
    ConfirmOverwrite,
    ConfirmDiscard
};

// Remembers which user action was waiting for the unsaved-changes prompt.
enum class PendingAction
{
    None,
    NewCanvas,
    OpenProject,
    QuitApp
};

// Short fading status message shown near the bottom of the window.
struct Toast
{
    string message;
    float secondsLeft;
    bool isError;
};

// Manages modal dialogs for New, Open, Save, Export, and safety prompts.
class Dialogs
{
public:
    Dialogs();

    bool isOpen() const;
    void requestAction(PendingAction action, const Editor& editor, Toast& toast);
    void openSaveDialog(const string& suggestedName);
    void openExportDialog(const string& suggestedName);

    void updateAndDraw(Editor& editor, Toast& toast, bool& wantsToQuit, bool& needsViewFit);

private:
    void close();
    void runPendingAction(const Editor& editor, Toast& toast, bool& wantsToQuit);
    void handleTextInput();
    void drawBackdrop() const;
    void drawNameDialog(Editor& editor, Toast& toast);
    void drawOpenDialog(Editor& editor, Toast& toast, bool& needsViewFit);
    void drawNewCanvasDialog(Editor& editor, Toast& toast, bool& needsViewFit);
    void drawOverwriteDialog(Editor& editor, Toast& toast);
    void drawDiscardDialog(const Editor& editor, Toast& toast, bool& wantsToQuit);
    void commitSaveOrExport(Editor& editor, Toast& toast, bool checkOverwrite);

    DialogMode mode;
    DialogMode pendingOverwriteMode;
    PendingAction pendingAction;
    string nameInput;
    string inlineError;
    vector<string> fileNames;
    int scrollOffset;
};
