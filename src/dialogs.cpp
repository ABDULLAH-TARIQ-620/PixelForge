#include <raylib.h>

#include "dialogs.h"
#include "fileio.h"
#include "theme.h"
#include "ui.h"

using namespace std;

const int MAX_NAME_LENGTH = 30;
const int OPEN_ROW_HEIGHT = 32;
const int OPEN_VISIBLE_ROWS = 7;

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
    inlineError.clear();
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

// Opens the saved-projects list dialog.
void Dialogs::openLoadDialog(const Editor& editor, Toast& toast)
{
    string errorMessage;
    fileNames = listSavedProjects(errorMessage);
    if (!errorMessage.empty())
    {
        showToast(toast, errorMessage, true);
        return;
    }

    (void)editor;
    mode = DialogMode::OpenList;
    scrollOffset = 0;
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
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 10, 10, 14, 170 });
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
            close();
        }
        else
        {
            showToast(toast, errorMessage, true);
            close();
        }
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
    float boxHeight = 188.0f;
    Rectangle box = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - boxHeight) / 2.0f,
        boxWidth,
        boxHeight
    };

    DrawRectangleRec(box, THEME_PANEL);
    DrawRectangleLinesEx(box, 2.0f, THEME_PANEL_BORDER);

    const char* title = "Save Project (.pxf)";
    const char* actionLabel = "Save";
    if (mode == DialogMode::ExportName)
    {
        title = "Export PNG Image";
        actionLabel = "Export";
    }

    DrawText(title, static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 16.0f), 18, THEME_TEXT);
    DrawText("Name (letters, digits, - or _):", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 46.0f), 14, THEME_TEXT_DIM);

    Rectangle inputRect = { box.x + 18.0f, box.y + 70.0f, boxWidth - 36.0f, 34.0f };
    DrawRectangleRec(inputRect, THEME_BG);
    DrawRectangleLinesEx(inputRect, 1.0f, THEME_ACCENT);

    string shown = nameInput + "_";
    DrawText(shown.c_str(), static_cast<int>(inputRect.x + 10.0f), static_cast<int>(inputRect.y + 9.0f), 16, THEME_TEXT);

    if (!inlineError.empty())
    {
        DrawText(inlineError.c_str(), static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 112.0f), 13, Color{ 240, 110, 110, 255 });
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
void Dialogs::drawOpenDialog(Editor& editor, Toast& toast)
{
    float boxWidth = 420.0f;
    float boxHeight = 326.0f;
    Rectangle box = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) / 2.0f,
        (static_cast<float>(GetScreenHeight()) - boxHeight) / 2.0f,
        boxWidth,
        boxHeight
    };

    DrawRectangleRec(box, THEME_PANEL);
    DrawRectangleLinesEx(box, 2.0f, THEME_PANEL_BORDER);
    DrawText("Open Project (saves/)", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 16.0f), 18, THEME_TEXT);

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
        DrawText("No saved .pxf files yet.", static_cast<int>(box.x + 18.0f), static_cast<int>(listY + 10.0f), 15, THEME_TEXT_DIM);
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

    DrawRectangleRec(box, THEME_PANEL);
    DrawRectangleLinesEx(box, 2.0f, THEME_PANEL_BORDER);
    DrawText("Replace existing file?", static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 18.0f), 18, THEME_TEXT);
    DrawText(TextFormat("'%s' already exists.", nameInput.c_str()), static_cast<int>(box.x + 18.0f), static_cast<int>(box.y + 52.0f), 15, THEME_TEXT_DIM);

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

// Draws the active modal dialog and processes Esc/Enter/clicks.
void Dialogs::updateAndDraw(Editor& editor, Toast& toast)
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
        drawOpenDialog(editor, toast);
    }
    else if (mode == DialogMode::ConfirmOverwrite)
    {
        drawOverwriteDialog(editor, toast);
    }
}
