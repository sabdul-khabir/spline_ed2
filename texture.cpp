#include <windows.h>
#include <share.h>	//_fsopen sharing modes
#include <gl\gl.h>
#include <gl\glu.h>
#include <stdio.h>
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( once : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)

#include "texture.h"
#pragma hdrstop
//ed sak
extern HWND g_hMainWindow;
extern const char* GetGoodPath(const char* sname);	//splgeneral.cpp

TEXTURE::TEXTURE()
{
}

TEXTURE::~TEXTURE()
{
}

bool TEXTURE::LoadTGA()
{
	//GL_LINEAR is the best magnification filter (mipmap filters only apply to minification)
	return this->LoadTGA(GL_LINEAR, GL_LINEAR_MIPMAP_LINEAR, GL_CLAMP, GL_CLAMP, 1);
}

bool TEXTURE::LoadTGA(GLenum MagFilter, GLenum MinFilter, GLenum WrapS, GLenum WrapT, bool MipMap)
{
    GLubyte TGAheader[12]={0,0,2,0,0,0,0,0,0,0,0,0};                        // Uncompressed TGA Header
    GLubyte TGAcompare[12];                                                 // Used To Compare TGA Header
    GLubyte header[6];                                                      // First 6 Useful Bytes From The Header
    GLuint  bytesPerPixel;                                                  // Holds Number Of Bytes Per Pixel Used In The TGA File
    GLuint  imageSize;                                                      // Used To Store The Image Size When Setting Aside Ram
    GLuint  temp;                                                           // Temporary Variable
    GLuint  type=GL_RGBA;                                                   // Set The Default GL Mode To RBGA (32 BPP)
    FILE *file = NULL;
    const char* path = GetGoodPath(TexName);                                // Find the file (e.g. next to the .exe)
    file = _fsopen(path ? path : TexName, "rb", _SH_DENYNO);    // Open The TGA File
    if( file==NULL ||                                                       // Does File Even Exist?
    fread(TGAcompare,1,sizeof(TGAcompare),file)!=sizeof(TGAcompare) ||      // Are There 12 Bytes To Read?
    memcmp(TGAheader,TGAcompare,sizeof(TGAheader))!=0               ||      // Does The Header Match What We Want?
    fread(header,1,sizeof(header),file)!=sizeof(header))                    // If So Read Next 6 Header Bytes
    {
        if (file == NULL)                                                   // Did The File Even Exist? *Added Jim Strong*
        {
            MessageBox(g_hMainWindow,"Image file was not found","Error",MB_OK|MB_ICONERROR);
            return false;                                                   // Return False
        }
            if (TGAcompare[2] == 1)
                MessageBox(g_hMainWindow,"Image cannot be indexed color. \r\n Convert the image to RGB or RGBA.","Error",MB_OK|MB_ICONERROR);
            if (TGAcompare[2] == 3)
                MessageBox(g_hMainWindow,"Image cannot be greyscale color. \r\n Convert the image to RGB or RGBA.","Error",MB_OK|MB_ICONERROR);
            if (TGAcompare[2] == 9 || TGAcompare[2] == 10)
                MessageBox(g_hMainWindow,"Image cannot be compressed. \r\n Convert the image to an uncompressed format.","Error",MB_OK|MB_ICONERROR);
            fclose(file);                                                   // If Anything Failed, Close The File
            return false;                                                   // Return False
        }
        Width  = header[1] * 256 + header[0];                      // Determine The TGA Width      (highbyte*256+lowbyte)
        Height = header[3] * 256 + header[2];                      // Determine The TGA Height     (highbyte*256+lowbyte)
        if ( Width  <=0     ||                                      // Is The Width Less Than Or Equal To Zero
        Height <=0     ||                                          // Is The Height Less Than Or Equal To Zero
        (header[4]!=24 && header[4]!=32))                                   // Is The TGA 24 or 32 Bit?
        {
            fclose(file);                                                   // If Anything Failed, Close The File
            if (Width  <=0 || Height  <=0)
                MessageBox(g_hMainWindow,"Image must have a width and height greater than 0","Error",MB_OK|MB_ICONERROR);
            if (header[4]!=24 && header[4]!=32)
                MessageBox(g_hMainWindow,"Image must be 24 or 32 bit","Error",MB_OK|MB_ICONERROR);
            return false;                                               // Return False
        }
        Bpp    = header[4];                                        // Grab The TGA's Bits Per Pixel (24 or 32)
        bytesPerPixel   = Bpp/8;                                   // Divide By 8 To Get The Bytes Per Pixel
        imageSize       = Width*Height*bytesPerPixel;     // Calculate The Memory Required For The TGA Data
        ImageData = (GLubyte *)malloc(imageSize);                    // Reserve Memory To Hold The TGA Data
        if (ImageData == NULL ||                                     // Does The Storage Memory Exist?
        fread(ImageData, 1, imageSize, file)!=imageSize)           // Does The Image Size Match The Memory Reserved?
        {
            if (ImageData!=NULL)                                    // Was Image Data Loaded
                free(ImageData);                                   // If So, Release The Image Data
            MessageBox(g_hMainWindow,"Image load failed for unknown reason.","Error",MB_OK|MB_ICONERROR);
            fclose(file);                                                   // Close The File
            return false;                                                   // Return False
        }
        for (GLuint i=0; i<(GLuint)imageSize; i+=bytesPerPixel)                 // Loop Through The Image Data
        {                                                                   // Swaps The 1st And 3rd Bytes ('R'ed and 'B'lue)
            temp = ImageData[i];                                     // Temporarily Store The Value At Image Data 'i'
            ImageData[i] = ImageData[i + 2];                       // Set The 1st Byte To The Value Of The 3rd Byte
            ImageData[i + 2] = (GLubyte)temp;                               // Set The 3rd Byte To The Value In 'temp' (1st Byte Value)
        }
        fclose(file);                                                      // Close The File

        // Build A Texture From The Data
        glGenTextures(1, &TexID);                                // Generate OpenGL texture IDs
        glBindTexture(GL_TEXTURE_2D, TexID);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, MagFilter);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, MinFilter);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, WrapS);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, WrapT);

        if (Bpp==24)                                             // Was The TGA 24 Bits
        {
            type=GL_RGB;                                                    // If So Set The 'type' To GL_RGB
        }
    	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	if (MipMap)
		gluBuild2DMipmaps(GL_TEXTURE_2D, type, Width, Height, type, GL_UNSIGNED_BYTE, ImageData);
    else
        glTexImage2D(GL_TEXTURE_2D, 0, type, Width, Height, 0, type, GL_UNSIGNED_BYTE, ImageData);
    free(ImageData);
    return true;                                                        // Texture Building Went Ok, Return True
}
