// Image file loading (see imageload.h).

#include <windows.h>
#include <share.h>	//_fsopen sharing modes
#include <wincodec.h>
#include <wrl/client.h>
#include <stdio.h>
#include <string.h>
#include <vector>

#include "herrors.h"
#include "imageload.h"

using Microsoft::WRL::ComPtr;

namespace
{

IWICImagingFactory* s_pFactory = nullptr;   // released by ShutdownImageLoader()

IWICImagingFactory* GetFactory()
{
	if (!s_pFactory)
	{
		// COM is initialised once on the UI thread in WinMain().
		HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
		                              IID_PPV_ARGS(&s_pFactory));
		if (FAILED(hr))
		{
			TRACE("LoadImageFile: cannot create the WIC imaging factory (0x%08lX)", (unsigned long)hr);
			s_pFactory = nullptr;
		}
	}
	return s_pFactory;
}

bool ReadWholeFile(const char* filename, std::vector<unsigned char>& data)
{
	FILE* fp = nullptr;
	if ((fp = _fsopen(filename, "rb", _SH_DENYNO)) == NULL)
		return false;

	bool ok = false;
	if (fseek(fp, 0, SEEK_END) == 0)
	{
		long size = ftell(fp);
		if (size > 0 && fseek(fp, 0, SEEK_SET) == 0)
		{
			data.resize((size_t)size);
			ok = fread(data.data(), 1, data.size(), fp) == data.size();
		}
	}
	fclose(fp);
	return ok;
}

bool HasExtension(const char* filename, const char* ext)
{
	const char* dot = strrchr(filename, '.');
	return dot && _stricmp(dot, ext) == 0;
}

// --- Targa ------------------------------------------------------------------

unsigned char Expand5(unsigned v) { return (unsigned char)((v * 255 + 15) / 31); }

// Decodes one stored Targa pixel to RGBA.
void TgaPixel(const unsigned char* p, int bits, bool grey, bool alphaBit, unsigned char* rgba)
{
	if (grey)
	{
		rgba[0] = rgba[1] = rgba[2] = p[0];
		rgba[3] = (bits == 16) ? p[1] : 255;
		return;
	}
	switch (bits)
	{
	case 15:
	case 16:
	{
		unsigned v = p[0] | (p[1] << 8);
		rgba[0] = Expand5((v >> 10) & 31);
		rgba[1] = Expand5((v >> 5) & 31);
		rgba[2] = Expand5(v & 31);
		rgba[3] = (alphaBit && !(v & 0x8000)) ? 0 : 255;
		break;
	}
	case 24:
		rgba[0] = p[2]; rgba[1] = p[1]; rgba[2] = p[0]; rgba[3] = 255;
		break;
	default: // 32
		rgba[0] = p[2]; rgba[1] = p[1]; rgba[2] = p[0]; rgba[3] = p[3];
		break;
	}
}

// Decodes a Targa file (types 1, 2, 3 and their RLE forms 9, 10, 11) to RGBA,
// rows in file order (mirrored left-to-right if the file says so, as DevIL did).
bool LoadTga(const char* filename, std::vector<unsigned char>& rgba, int& width, int& height)
{
	std::vector<unsigned char> file;
	if (!ReadWholeFile(filename, file) || file.size() < 18)
		return false;

	const unsigned char* h = file.data();
	const int idLength   = h[0];
	const int cmapType   = h[1];
	const int imageType  = h[2];
	const int cmapFirst  = h[3] | (h[4] << 8);
	const int cmapLength = h[5] | (h[6] << 8);
	const int cmapBits   = h[7];
	width                = h[12] | (h[13] << 8);
	height               = h[14] | (h[15] << 8);
	const int bits       = h[16];
	const int desc       = h[17];

	const bool rle   = imageType >= 9;
	const int  base  = imageType & 7;            // 1 colour-mapped, 2 true-colour, 3 greyscale
	const bool alpha = (desc & 0x0F) != 0;
	if (width <= 0 || height <= 0 || base < 1 || base > 3)
		return false;
	if (base == 1 && (cmapType != 1 || (bits != 8 && bits != 16)))
		return false;
	if (base == 2 && bits != 15 && bits != 16 && bits != 24 && bits != 32)
		return false;
	if (base == 3 && bits != 8 && bits != 16)
		return false;

	size_t pos = 18 + (size_t)idLength;

	// Colour map, converted to RGBA up front.
	std::vector<unsigned char> palette;
	if (cmapType == 1)
	{
		const int entryBytes = (cmapBits + 7) / 8;
		if (cmapBits != 15 && cmapBits != 16 && cmapBits != 24 && cmapBits != 32)
			return false;
		if (pos + (size_t)cmapLength * entryBytes > file.size())
			return false;
		palette.resize((size_t)cmapLength * 4);
		for (int i = 0; i < cmapLength; ++i)
			TgaPixel(&file[pos + (size_t)i * entryBytes], cmapBits, false, alpha, &palette[(size_t)i * 4]);
		pos += (size_t)cmapLength * entryBytes;
	}

	const int    pixelBytes = (bits + 7) / 8;
	const size_t count      = (size_t)width * height;
	rgba.assign(count * 4, 0);

	auto decode = [&](const unsigned char* p, unsigned char* out) -> bool
	{
		if (base != 1)
		{
			TgaPixel(p, bits, base == 3, alpha, out);
			return true;
		}
		int index = ((bits == 16) ? (p[0] | (p[1] << 8)) : p[0]) - cmapFirst;
		if (index < 0 || index >= cmapLength)
			return false;
		memcpy(out, &palette[(size_t)index * 4], 4);
		return true;
	};

	size_t done = 0;
	while (done < count)
	{
		size_t run = 1;
		bool   repeat = false;
		if (rle)
		{
			if (pos >= file.size())
				return false;
			unsigned char packet = file[pos++];
			run    = (size_t)(packet & 0x7F) + 1;
			repeat = (packet & 0x80) != 0;
			if (run > count - done)
				run = count - done;
		}
		else
		{
			run = count;
		}

		for (size_t i = 0; i < run; ++i)
		{
			if (!repeat || i == 0)
			{
				if (pos + pixelBytes > file.size())
					return false;
				if (!decode(&file[pos], &rgba[done * 4]))
					return false;
				pos += pixelBytes;
			}
			else
			{
				memcpy(&rgba[done * 4], &rgba[(done - 1) * 4], 4);
			}
			++done;
		}
	}

	if (desc & 0x10) // stored right-to-left
	{
		for (int y = 0; y < height; ++y)
		{
			unsigned char* row = &rgba[(size_t)y * width * 4];
			for (int l = 0, r = width - 1; l < r; ++l, --r)
				for (int c = 0; c < 4; ++c)
				{
					unsigned char t = row[l * 4 + c];
					row[l * 4 + c] = row[r * 4 + c];
					row[r * 4 + c] = t;
				}
		}
	}
	return true;
}

// --- Windows Imaging Component ----------------------------------------------

// True unless the bitmap header says the rows are stored top-down (negative height).
bool BmpIsBottomUp(const char* filename)
{
	FILE* fp = nullptr;
	if ((fp = _fsopen(filename, "rb", _SH_DENYNO)) == NULL)
		return true;
	unsigned char h[26] = {};
	size_t n = fread(h, 1, sizeof(h), fp);
	fclose(fp);
	if (n < sizeof(h) || h[0] != 'B' || h[1] != 'M')
		return true;
	unsigned headerSize = h[14] | (h[15] << 8) | (h[16] << 16) | ((unsigned)h[17] << 24);
	if (headerSize == 12)   // BITMAPCOREHEADER: always bottom-up
		return true;
	int biHeight = (int)(h[22] | (h[23] << 8) | (h[24] << 16) | ((unsigned)h[25] << 24));
	return biHeight > 0;
}

bool LoadWic(const char* filename, std::vector<unsigned char>& rgba, int& width, int& height, bool& bottomUp)
{
	IWICImagingFactory* factory = GetFactory();
	if (!factory)
		return false;

	wchar_t wideName[MAX_PATH * 2];
	if (!MultiByteToWideChar(CP_ACP, 0, filename, -1, wideName, (int)(sizeof(wideName) / sizeof(wideName[0]))))
		return false;

	ComPtr<IWICBitmapDecoder> decoder;
	if (FAILED(factory->CreateDecoderFromFilename(wideName, nullptr, GENERIC_READ,
	                                              WICDecodeMetadataCacheOnDemand, &decoder)))
		return false;

	ComPtr<IWICBitmapFrameDecode> frame;
	if (FAILED(decoder->GetFrame(0, &frame)))
		return false;

	UINT w = 0, h = 0;
	if (FAILED(frame->GetSize(&w, &h)) || w == 0 || h == 0)
		return false;

	ComPtr<IWICFormatConverter> converter;
	if (FAILED(factory->CreateFormatConverter(&converter)) ||
	    FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone,
	                                 nullptr, 0.0, WICBitmapPaletteTypeCustom)))
		return false;

	rgba.resize((size_t)w * h * 4);
	if (FAILED(converter->CopyPixels(nullptr, w * 4, (UINT)rgba.size(), rgba.data())))
		return false;

	GUID container = {};
	decoder->GetContainerFormat(&container);
	bottomUp = (container == GUID_ContainerFormatBmp) && BmpIsBottomUp(filename);

	width = (int)w;
	height = (int)h;
	return true;
}

// Converts RGBA pixels to 'channels' bytes per pixel, optionally reversing the row order.
void ConvertPixels(const std::vector<unsigned char>& rgba, int width, int height, bool flipRows,
                   int channels, std::vector<unsigned char>& out)
{
	out.resize((size_t)width * height * channels);
	for (int y = 0; y < height; ++y)
	{
		const unsigned char* s = &rgba[(size_t)(flipRows ? height - 1 - y : y) * width * 4];
		unsigned char*       d = &out[(size_t)y * width * channels];
		for (int x = 0; x < width; ++x, s += 4, d += channels)
		{
			switch (channels)
			{
			case 1:
			case 2:
				// Same luminance weights DevIL used.
				d[0] = (unsigned char)(s[0] * 0.212671f + s[1] * 0.715160f + s[2] * 0.072169f);
				if (channels == 2)
					d[1] = s[3];
				break;
			case 3:
				d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
				break;
			default:
				d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
				break;
			}
		}
	}
}

} // namespace

bool LoadImageFile(const char* filename, int channels, LoadedImage& out)
{
	out = LoadedImage();
	if (!filename || !*filename || channels < 1 || channels > 4)
		return false;

	std::vector<unsigned char> rgba;
	int  width = 0, height = 0;
	bool bottomUp = false;   // only matters for WIC, which always decodes top-down

	bool ok;
	if (HasExtension(filename, ".tga"))
		ok = LoadTga(filename, rgba, width, height);
	else
		ok = LoadWic(filename, rgba, width, height, bottomUp);

	if (!ok)
		return false;

	ConvertPixels(rgba, width, height, bottomUp, channels, out.pixels);
	out.width = width;
	out.height = height;
	out.channels = channels;
	return true;
}

void ShutdownImageLoader(void)
{
	if (s_pFactory)
	{
		s_pFactory->Release();
		s_pFactory = nullptr;
	}
}
