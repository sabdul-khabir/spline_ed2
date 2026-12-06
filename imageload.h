// Image file loading.
//
// Replaces the DevIL image library the program used originally. BMP, PNG, JPEG,
// GIF, TIFF and ICO files are decoded with the Windows Imaging Component (WIC),
// which ships with Windows; Targa (.tga) files, which WIC does not support, are
// decoded by a small built-in reader.
//
// Row order matches what the program received from DevIL (which never had
// IL_ORIGIN_SET enabled): rows are returned in the file's own order, so BMP and
// most TGA files come back bottom-up, PNG/JPEG/GIF/TIFF top-down. Textures
// therefore map onto existing models exactly as before.

#ifndef IMAGELOAD_H
#define IMAGELOAD_H

#include <vector>

struct LoadedImage
{
	int width = 0;
	int height = 0;
	int channels = 0;                 // 1 = luminance, 2 = luminance+alpha, 3 = RGB, 4 = RGBA
	std::vector<unsigned char> pixels; // width * height * channels bytes, rows tightly packed
};

// Loads 'filename' and converts it to 'channels' (1, 2, 3 or 4) bytes per pixel.
// Returns false (and leaves 'out' empty) if the file cannot be read or decoded.
bool LoadImageFile(const char* filename, int channels, LoadedImage& out);

// Releases the shared WIC factory. Call once before CoUninitialize().
void ShutdownImageLoader(void);

#endif
