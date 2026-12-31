// Copyright (c) 2026 Abdullah Tariq. All rights reserved.

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <raylib.h>

#include "fileio.h"

using namespace std;

const char PXF_MAGIC[4] = { 'P', 'X', 'F', '1' };
const uint32_t PXF_VERSION = 1;

// Returns true only for supported PixelForge canvas widths.
static bool isValidCanvasDimension(uint32_t value)
{
    return value == 16 || value == 32 || value == 64 || value == 128;
}

// Makes sure the saves and exports folders exist next to the executable.
bool ensureProjectFolders(string& errorMessage)
{
    error_code ec;
    filesystem::create_directories("saves", ec);
    if (ec)
    {
        errorMessage = "Could not create the saves folder.";
        return false;
    }

    filesystem::create_directories("exports", ec);
    if (ec)
    {
        errorMessage = "Could not create the exports folder.";
        return false;
    }

    return true;
}

// Returns a sorted list of .pxf filenames inside the saves folder.
vector<string> listSavedProjects(string& errorMessage)
{
    vector<string> names;
    error_code ec;

    if (!filesystem::exists("saves", ec) || ec)
    {
        errorMessage = "Could not open the saves folder.";
        return names;
    }

    for (const filesystem::directory_entry& entry : filesystem::directory_iterator("saves", ec))
    {
        if (ec)
        {
            errorMessage = "Could not read files in saves.";
            return names;
        }

        if (entry.is_regular_file(ec) && entry.path().extension() == ".pxf")
        {
            names.push_back(entry.path().filename().string());
        }
    }

    sort(names.begin(), names.end());
    return names;
}

// Returns true when a file exists at path.
bool fileExists(const string& path)
{
    error_code ec;
    return filesystem::exists(path, ec) && !ec;
}

// Saves the canvas in custom binary PXF1 format.
bool writeProjectFile(const Canvas& canvas, const string& path, string& errorMessage)
{
    ofstream file(path, ios::binary);
    if (!file.is_open())
    {
        errorMessage = "Could not open the file for saving.";
        return false;
    }

    uint32_t width = static_cast<uint32_t>(canvas.getWidth());
    uint32_t height = static_cast<uint32_t>(canvas.getHeight());
    uint32_t pixelTotal = width * height;
    const vector<Color>& pixels = canvas.getPixels();

    file.write(PXF_MAGIC, 4);
    file.write(reinterpret_cast<const char*>(&PXF_VERSION), sizeof(PXF_VERSION));
    file.write(reinterpret_cast<const char*>(&width), sizeof(width));
    file.write(reinterpret_cast<const char*>(&height), sizeof(height));
    file.write(reinterpret_cast<const char*>(&pixelTotal), sizeof(pixelTotal));
    file.write(reinterpret_cast<const char*>(pixels.data()), static_cast<streamsize>(pixelTotal * sizeof(Color)));
    file.close();

    if (!file)
    {
        errorMessage = "Failed while writing the project file.";
        return false;
    }

    return true;
}

// Validates the PXF1 header and returns width/height if valid.
static bool readProjectHeader(ifstream& file, uint32_t& width, uint32_t& height, string& errorMessage)
{
    char magic[4] = { 0, 0, 0, 0 };
    uint32_t version = 0;
    uint32_t pixelTotal = 0;

    file.read(magic, 4);
    file.read(reinterpret_cast<char*>(&version), sizeof(version));
    file.read(reinterpret_cast<char*>(&width), sizeof(width));
    file.read(reinterpret_cast<char*>(&height), sizeof(height));
    file.read(reinterpret_cast<char*>(&pixelTotal), sizeof(pixelTotal));

    if (!file || magic[0] != 'P' || magic[1] != 'X' || magic[2] != 'F' || magic[3] != '1')
    {
        errorMessage = "This is not a valid PixelForge (.pxf) file.";
        return false;
    }

    if (version != PXF_VERSION || width != height || !isValidCanvasDimension(width) || pixelTotal != width * height)
    {
        errorMessage = "Unsupported or damaged .pxf header.";
        return false;
    }

    return true;
}

// Loads and validates a binary PXF1 file before updating canvas.
bool readProjectFile(Canvas& canvas, const string& path, string& errorMessage)
{
    ifstream file(path, ios::binary);
    if (!file.is_open())
    {
        errorMessage = "Could not open the project file.";
        return false;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    if (!readProjectHeader(file, width, height, errorMessage))
    {
        return false;
    }

    uint32_t pixelTotal = width * height;
    vector<Color> loadedPixels(pixelTotal, BLANK);
    file.read(reinterpret_cast<char*>(loadedPixels.data()), static_cast<streamsize>(pixelTotal * sizeof(Color)));

    if (!file)
    {
        errorMessage = "The project file is cut off or damaged.";
        return false;
    }

    char extraByte = 0;
    if (file.read(&extraByte, 1))
    {
        errorMessage = "The project file has unexpected extra data.";
        return false;
    }

    Canvas loadedCanvas(static_cast<int>(width), static_cast<int>(height));
    loadedCanvas.setPixels(loadedPixels);
    canvas = loadedCanvas;
    return true;
}

// Exports the canvas as a transparent PNG image at true sprite size.
bool writePngFile(const Canvas& canvas, const string& path, string& errorMessage)
{
    vector<Color> copy = canvas.getPixels();

    Image image;
    image.data = copy.data();
    image.width = canvas.getWidth();
    image.height = canvas.getHeight();
    image.mipmaps = 1;
    image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

    if (!ExportImage(image, path.c_str()))
    {
        errorMessage = "Could not export the PNG image.";
        return false;
    }

    return true;
}
