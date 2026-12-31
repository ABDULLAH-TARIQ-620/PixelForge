// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include <raylib.h>

#include "dialogs.h"
#include "fileio.h"
#include "theme.h"
#include "ui.h"

using namespace std;

const int MAX_NAME_LENGTH = 30;
const int OPEN_ROW_HEIGHT = 32;
const int OPEN_VISIBLE_ROWS = 7;
const int CANVAS_SIZES[4] = { 16, 32, 64, 128 };

// Returns true for allowed filename characters: letters, digits, '-', '_'.
static bool isAllowedNameChar(int codepoint)
{
    bool isUpper = (codepoint >= 'A' && codepoint <= 'Z');
    bool isLower = (codepoint >= 'a' && codepoint <= 'z');
    bool isDigit = (codepoint >= '0' && codepoint <= '9');
    return isUpper || isLower || isDigit || codepoint == '-' || codepoint == '_';
}

// Sets a temporary toast message for 2.8 seconds.
static void showToast(Toast& toast, const string& message, bool isError)
{
    toast.message = message;
    toast.secondsLeft = 2.8f;
    toast.isError = isError;
}

// Initializes dialogs in the closed state.
Dialogs::Dialogs()
{
    mode = DialogMode::None;
    pendingOverwriteMode = DialogMode::None;
    pendingAction = PendingAction::None;
    scrollOffset = 0;
}

// Returns true while any modal dialog is open.
bool Dialogs::isOpen() const
{
    return mode != DialogMode::None;
}

// Closes any active dialog and clears temporary state.
void Dialogs::close()
{
    mode = DialogMode::None;
    pendingOverwriteMode = DialogMode::None;
    pendingAction = PendingAction::None;
    inlineError.clear();
}

// Starts the target action, or asks first if there are unsaved changes.
void Dialogs::requestAction(PendingAction action, const Editor& editor, Toast& toast)
{
    pendingAction = action;
    if (editor.hasUnsaved())
    {
        mode = DialogMode::ConfirmDiscard;
        inlineError.clear();
        return;
    }

    bool unusedQuit = false;
    runPendingAction(editor, toast, unusedQuit);
}

// Executes New, Open, or Quit once unsaved changes are handled.
void Dialogs::runPendingAction(const Editor& editor, Toast& toast, bool& wantsToQuit)
{
    PendingAction action = pendingAction;
    pendingAction = PendingAction::None;

    if (action == PendingAction::NewCanvas)
    {
        mode = DialogMode::NewCanvasSize;
        inlineError.clear();
        return;
    }

    if (action == PendingAction::QuitApp)
    {
        wantsToQuit = true;
        close();
        return;
    }

    if (action == PendingAction::OpenProject)
    {
        string errorMessage;
        fileNames = listSavedProjects(errorMessage);
        if (!errorMessage.empty())
        {
            showToast(toast, errorMessage, true);
            close();
            return;
        }
        (void)editor;
        mode = DialogMode::OpenList;
        scrollOffset = 0;
        inlineError.clear();
    }
}

// Opens the Save Project name dialog.
void Dialogs::openSaveDialog(const string& suggestedName)
{
    mode = DialogMode::SaveName;
    nameInput = suggestedName;
    inlineError.clear();
}

// Opens the Export PNG name dialog.
void Dialogs::openExportDialog(const string& suggestedName)
{
    mode = DialogMode::ExportName;
    nameInput = suggestedName;
    inlineError.clear();
}

// Reads typed letters and Backspace into nameInput.
void Dialogs::handleTextInput()
{
    int keyChar = GetCharPressed();
    while (keyChar > 0)
    {
        if (isAllowedNameChar(keyChar) && static_cast<int>(nameInput.size()) < MAX_NAME_LENGTH)
        {
            nameInput.push_back(static_cast<char>(keyChar));
            inlineError.clear();
        }
        keyChar = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !nameInput.empty())
    {
        nameInput.pop_back();
        inlineError.clear();
    }
}

// Draws a dark semi-transparent overlay behind the dialog box.
void Dialogs::drawBackdrop() const
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 10, 10, 14, 175 });
}

// Attempts to save or export, asking first if overwriting a different file.
void Dialogs::commitSaveOrExport(Editor& editor, Toast& toast, bool checkOverwrite)
{
    if (nameInput.empty())
    {
        inlineError = "Please enter a name (1-30 letters, digits, - or _).";
        return;
    }

    if (mode == DialogMode::SaveName || pendingOverwriteMode == DialogMode::SaveName)
    {
        string targetPath = "saves/" + nameInput + ".pxf";
        if (checkOverwrite && fileExists(targetPath) && targetPath != editor.getProjectPath())
        {
            pendingOverwriteMode = DialogMode::SaveName;
            mode = DialogMode::ConfirmOverwrite;
            return;
        }

        string errorMessage;
        if (editor.saveProject(nameInput, errorMessage))
        {
            showToast(toast, "Saved " + nameInput + ".pxf", false);
        }
        else
        {
            showToast(toast, errorMessage, true);
        }
        close();
        return;
    }

    string targetPng = "exports/" + nameInput + ".png";
    if (checkOverwrite && fileExists(targetPng))
    {
        pendingOverwriteMode = DialogMode::ExportName;
        mode = DialogMode::ConfirmOverwrite;
        return;
    }

    string errorMessage;
    if (editor.exportImage(nameInput, errorMessage))
    {
        showToast(toast, "Exported exports/" + nameInput + ".png", false);
    }
    else
    {
        showToast(toast, errorMessage, true);
    }
    close();
}

// Draws the filename input box for Save and Export.
void Dialogs::drawNameDialog(Editor& editor, Toast& toast)
{
    handleTextInput();

    float boxWidth = 420.0f;
    float boxHeight = 192.0f;
    Rectangle box = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - boxHeight) / 2.0f,
        boxWidth,
        boxHeight
    };

    DrawRectangleRounded(box, 0.06f, 8, THEME_PANEL);
    DrawRectangleRoundedLinesEx(box, 0.06f, 8, 2.0f, THEME_PANEL_BORDER);

    const char* title = "Save Project (.pxf)";
    const char* actionLabel = "Save";
    if (mode == DialogMode::ExportName)
    {
        title = "Export PNG Image";
        actionLabel = "Export";
    }

    drawUiText(title, static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 16.0f), 20, THEME_TEXT);
    drawUiText("Name (letters, digits, - or _):", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 46.0f), 15, THEME_TEXT_DIM);

    Rectangle inputRect = { box.x + 18.0f, box.y + 70.0f, boxWidth - 36.0f, 34.0f };
    DrawRectangleRounded(inputRect, 0.14f, 6, THEME_BG);
    DrawRectangleRoundedLinesEx(inputRect, 0.14f, 6, 1.5f, THEME_ACCENT);

    string shown = nameInput + "_";
    drawUiText(shown.c_str(), static_cast<int>(inputRect.x + 10.0f), static_cast<int>(inputRect.y + 8.0f), 17, THEME_TEXT);

    if (!inlineError.empty())
    {
        drawUiText(inlineError.c_str(), static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 112.0f), 14, Color{ 240, 110, 110, 255 });
    }

    Rectangle confirmButton = { box.x + boxWidth - 196.0f, box.y + boxHeight - 46.0f, 84.0f, 32.0f };
    Rectangle cancelButton = { box.x + boxWidth - 102.0f, box.y + boxHeight - 46.0f, 84.0f, 32.0f };

    if (drawButton(confirmButton, actionLabel, true) || IsKeyPressed(KEY_ENTER))
    {
        commitSaveOrExport(editor, toast, true);
    }

    if (drawButton(cancelButton, "Cancel", false))
    {
        close();
    }
}

// Draws the scrollable list of saved .pxf files.
void Dialogs::drawOpenDialog(Editor& editor, Toast& toast, bool& needsViewFit)
{
    float boxWidth = 420.0f;
    float boxHeight = 326.0f;
    Rectangle box = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - boxHeight) / 2.0f,
        boxWidth,
        boxHeight
    };

    DrawRectangleRounded(box, 0.04f, 8, THEME_PANEL);
    DrawRectangleRoundedLinesEx(box, 0.04f, 8, 2.0f, THEME_PANEL_BORDER);
    drawUiText("Open Project (saves/)", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 16.0f), 20, THEME_TEXT);

    int maxScroll = static_cast<int>(fileNames.size()) - OPEN_VISIBLE_ROWS;
    if (maxScroll < 0)
    {
        maxScroll = 0;
    }

    float wheel = GetMouseWheelMove();
    if (wheel < 0.0f && scrollOffset < maxScroll)
    {
        scrollOffset++;
    }
    else if (wheel > 0.0f && scrollOffset > 0)
    {
        scrollOffset--;
    }

    float listY = box.y + 50.0f;
    if (fileNames.empty())
    {
        drawUiText("No saved .pxf files yet.", static_cast<int>(box.x + 18.0f), static_cast<int>(listY + 10.0f), 16, THEME_TEXT_DIM);
    }

    for (int row = 0; row < OPEN_VISIBLE_ROWS; row++)
    {
        int fileIndex = scrollOffset + row;
        if (fileIndex >= static_cast<int>(fileNames.size()))
        {
            break;
        }

        Rectangle rowButton = { box.x + 18.0f, listY + static_cast<float>(row * (OPEN_ROW_HEIGHT + 4)), boxWidth - 36.0f, static_cast<float>(OPEN_ROW_HEIGHT) };
        if (drawButton(rowButton, fileNames[fileIndex].c_str(), false))
        {
            string errorMessage;
            if (editor.openProject(fileNames[fileIndex], errorMessage))
            {
                needsViewFit = true;
                showToast(toast, "Opened " + fileNames[fileIndex], false);
            }
            else
            {
                showToast(toast, errorMessage, true);
            }
            close();
            return;
        }
    }

    Rectangle cancelButton = { box.x + boxWidth - 102.0f, box.y + boxHeight - 44.0f, 84.0f, 30.0f };
    if (drawButton(cancelButton, "Cancel", false))
    {
        close();
    }
}

// Draws the New Canvas size picker (16, 32, 64, 128).
void Dialogs::drawNewCanvasDialog(Editor& editor, Toast& toast, bool& needsViewFit)
{
    float boxWidth = 380.0f;
    float boxHeight = 200.0f;
    Rectangle box = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - boxHeight) / 2.0f,
        boxWidth,
        boxHeight
    };

    DrawRectangleRounded(box, 0.06f, 8, THEME_PANEL);
    DrawRectangleRoundedLinesEx(box, 0.06f, 8, 2.0f, THEME_PANEL_BORDER);
    drawUiText("New Canvas Size", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 18.0f), 20, THEME_TEXT);
    drawUiText("Choose a sprite grid size:", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 48.0f), 15, THEME_TEXT_DIM);

    float buttonWidth = (boxWidth - 36.0f - 24.0f) / 4.0f;
    for (int i = 0; i < 4; i++)
    {
        int gridSize = CANVAS_SIZES[i];
        Rectangle sizeButton = {
            box.x + 18.0f + static_cast<float>(i) * (buttonWidth + 8.0f),
            box.y + 84.0f,
            buttonWidth,
            40.0f
        };

        bool isCurrent = (editor.getVisibleCanvas().getWidth() == gridSize);
        if (drawButton(sizeButton, TextFormat("%dx%d", gridSize, gridSize), isCurrent))
        {
            editor.newCanvas(gridSize);
            needsViewFit = true;
            showToast(toast, TextFormat("Created %dx%d canvas", gridSize, gridSize), false);
            close();
            return;
        }
    }

    Rectangle cancelButton = { box.x + boxWidth - 102.0f, box.y + boxHeight - 46.0f, 84.0f, 32.0f };
    if (drawButton(cancelButton, "Cancel", false))
    {
        close();
    }
}

// Draws the overwrite confirmation prompt.
void Dialogs::drawOverwriteDialog(Editor& editor, Toast& toast)
{
    float boxWidth = 380.0f;
    float boxHeight = 148.0f;
    Rectangle box = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - boxHeight) / 2.0f,
        boxWidth,
        boxHeight
    };

    DrawRectangleRounded(box, 0.06f, 8, THEME_PANEL);
    DrawRectangleRoundedLinesEx(box, 0.06f, 8, 2.0f, THEME_PANEL_BORDER);
    drawUiText("Replace existing file?", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 18.0f), 20, THEME_TEXT);
    drawUiText(TextFormat("'%s' already exists.", nameInput.c_str()), static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 52.0f), 16, THEME_TEXT_DIM);

    Rectangle replaceButton = { box.x + boxWidth - 196.0f, box.y + boxHeight - 46.0f, 84.0f, 32.0f };
    Rectangle cancelButton = { box.x + boxWidth - 102.0f, box.y + boxHeight - 46.0f, 84.0f, 32.0f };

    if (drawButton(replaceButton, "Replace", true) || IsKeyPressed(KEY_ENTER))
    {
        commitSaveOrExport(editor, toast, false);
    }

    if (drawButton(cancelButton, "Cancel", false))
    {
        close();
    }
}

// Draws the "Discard unsaved changes?" safety confirmation popup.
void Dialogs::drawDiscardDialog(const Editor& editor, Toast& toast, bool& wantsToQuit)
{
    float boxWidth = 390.0f;
    float boxHeight = 154.0f;
    Rectangle box = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - boxHeight) / 2.0f,
        boxWidth,
        boxHeight
    };

    DrawRectangleRounded(box, 0.06f, 8, THEME_PANEL);
    DrawRectangleRoundedLinesEx(box, 0.06f, 8, 2.0f, Color{ 230, 145, 70, 255 });
    drawUiText("Discard unsaved changes?", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 18.0f), 20, THEME_TEXT);
    drawUiText("Your recent drawing edits are not saved yet.", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 52.0f), 15, THEME_TEXT_DIM);

    Rectangle discardButton = { box.x + boxWidth - 196.0f, box.y + boxHeight - 46.0f, 84.0f, 32.0f };
    Rectangle cancelButton = { box.x + boxWidth - 102.0f, box.y + boxHeight - 46.0f, 84.0f, 32.0f };

    if (drawButton(discardButton, "Discard", true) || IsKeyPressed(KEY_ENTER))
    {
        runPendingAction(editor, toast, wantsToQuit);
        return;
    }

    if (drawButton(cancelButton, "Cancel", false))
    {
        close();
    }
}

// Draws the active modal dialog and processes Esc/Enter/clicks.
void Dialogs::updateAndDraw(Editor& editor, Toast& toast, bool& wantsToQuit, bool& needsViewFit)
{
    if (!isOpen())
    {
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        close();
        return;
    }

    drawBackdrop();

    if (mode == DialogMode::SaveName || mode == DialogMode::ExportName)
    {
        drawNameDialog(editor, toast);
    }
    else if (mode == DialogMode::OpenList)
    {
        drawOpenDialog(editor, toast, needsViewFit);
    }
    else if (mode == DialogMode::NewCanvasSize)
    {
        drawNewCanvasDialog(editor, toast, needsViewFit);
    }
    else if (mode == DialogMode::ConfirmOverwrite)
    {
        drawOverwriteDialog(editor, toast);
    }
    else if (mode == DialogMode::ConfirmDiscard)
    {
        drawDiscardDialog(editor, toast, wantsToQuit);
    }
}
