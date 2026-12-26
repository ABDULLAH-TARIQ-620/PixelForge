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
    ConfirmOverwrite
};

// Short fading status message shown near the bottom of the window.
struct Toast
{
    string message;
    float secondsLeft;
    bool isError;
};

// Manages modal dialogs for Open, Save, Export, and overwrite warnings.
class Dialogs
{
public:
    Dialogs();

    bool isOpen() const;
    void openSaveDialog(const string& suggestedName);
    void openExportDialog(const string& suggestedName);
    void openLoadDialog(const Editor& editor, Toast& toast);

    void updateAndDraw(Editor& editor, Toast& toast);

private:
    void close();
    void handleTextInput();
    void drawBackdrop() const;
    void drawNameDialog(Editor& editor, Toast& toast);
    void drawOpenDialog(Editor& editor, Toast& toast);
    void drawOverwriteDialog(Editor& editor, Toast& toast);
    void commitSaveOrExport(Editor& editor, Toast& toast, bool checkOverwrite);

    DialogMode mode;
    DialogMode pendingOverwriteMode;
    string nameInput;
    string inlineError;
    vector<string> fileNames;
    int scrollOffset;
};
