// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#pragma once

#include <string>
#include <vector>

#include "canvas.h"

using namespace std;

// Makes sure the saves and exports folders exist next to the executable.
bool ensureProjectFolders(string& errorMessage);

// Returns a sorted list of .pxf filenames inside the saves folder.
vector<string> listSavedProjects(string& errorMessage);

// Returns true when a file exists at path.
bool fileExists(const string& path);

// Saves the canvas in custom binary PXF1 format.
bool writeProjectFile(const Canvas& canvas, const string& path, string& errorMessage);

// Loads and validates a binary PXF1 file before updating canvas.
bool readProjectFile(Canvas& canvas, const string& path, string& errorMessage);

// Exports the canvas as a transparent PNG image at true sprite size.
bool writePngFile(const Canvas& canvas, const string& path, string& errorMessage);
