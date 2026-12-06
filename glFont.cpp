//*********************************************************
//GLFONT.CPP -- glFont routines
//Copyright (c) 1998 Brad Fish
//See glFont.txt for terms of use
//November 10, 1998
//*********************************************************

#include <windows.h>
#include <share.h>	//_fsopen sharing modes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gl\gl.h>
#include <vector>
#include "glfont.h"

//*********************************************************
//Variables
//*********************************************************

//Current font
GLFONT *glFont;

//*********************************************************
//Functions
//*********************************************************
int glFontCreate (GLFONT *Font, const char *FileName, int /*Tex*/)
{
	FILE *Input = NULL;
	int Num;

	//Open font file
	if ((Input = _fsopen(FileName, "rb", _SH_DENYNO)) == NULL)
		return FALSE;

	//Read the glFont header. The file stores the 32-bit layout of GLFONT: five ints
	//followed by a 4-byte placeholder for the character pointer. Read it field by
	//field so the 64-bit build (8-byte pointer) reads the same 24 bytes.
	int header[6];
	if (fread(header, sizeof(int), 6, Input) != 6)
	{
		fclose(Input);
		return FALSE;
	}
	Font->TexWidth = header[1];
	Font->TexHeight = header[2];
	Font->IntStart = header[3];
	Font->IntEnd = header[4];
	Font->Char = NULL;

	//Get number of characters
	Num = Font->IntEnd - Font->IntStart + 1;
	if (Num <= 0 || Font->TexWidth <= 0 || Font->TexHeight <= 0)
	{
		fclose(Input);
		return FALSE;
	}

	//Allocate memory for characters
	if ((Font->Char = (GLFONTCHAR *)calloc(Num, sizeof(GLFONTCHAR))) == NULL)
	{
		fclose(Input);
		return FALSE;
	}

	//Read glFont characters
	fread(Font->Char, sizeof(GLFONTCHAR), Num, Input);

	//Read texture data (luminance + alpha, two bytes per texel)
	std::vector<unsigned char> TexBytes((size_t)Font->TexWidth * Font->TexHeight * 2);
	fread(TexBytes.data(), 1, TexBytes.size(), Input);
	fclose(Input);

	//Create a texture name of our own instead of assuming a fixed one is free
	GLuint tex = 0;
	glGenTextures(1, &tex);
	Font->Tex = (int)tex;

	//Set texture attributes
	glBindTexture(GL_TEXTURE_2D, Font->Tex);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
		GL_CLAMP);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
		GL_CLAMP);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,
		GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
		GL_LINEAR);
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,
		GL_MODULATE);

	//Create texture
	glTexImage2D(GL_TEXTURE_2D, 0, 2, Font->TexWidth,
		Font->TexHeight, 0, GL_LUMINANCE_ALPHA,
		GL_UNSIGNED_BYTE, TexBytes.data());

	//Return pointer to new font
	return TRUE;
}
//*********************************************************
void glFontDestroy (GLFONT *Font)
{
	//Free character memory
	free(Font->Char);
	Font->Char = NULL;
}
//*********************************************************
void glFontBegin (GLFONT *Font)
{
	//Save pointer to font structure
	if (Font->Char != NULL)
		glFont = Font;
	else
		glFont = NULL;

	//Bind to font texture
	glBindTexture(GL_TEXTURE_2D, Font->Tex);
}
//*********************************************************
void glFontEnd (void)
{
	//Font no longer current
	glFont = NULL;
}
//*********************************************************
void glFontTextOut (const char *String, float x, float y,
	float z)
{
	size_t Length, i;
	GLFONTCHAR *Char;

	//Return if we don't have a valid glFont
	if (glFont == NULL)
		return;

	//Get length of string
	Length = strlen(String);

	//Begin rendering quads
	glBegin(GL_QUADS);

	//Loop through characters
	for (i = 0; i < Length; i++)
	{
		//Skip characters the font does not contain
		int c = (unsigned char)String[i];
		if (c < glFont->IntStart || c > glFont->IntEnd)
			continue;

		//Get pointer to glFont character
		Char = &glFont->Char[c - glFont->IntStart];

		//Specify vertices and texture coordinates
		glTexCoord2f(Char->tx1, Char->ty1);
		glVertex3f(x, y, z);
		glTexCoord2f(Char->tx1, Char->ty2);
		glVertex3f(x, y - Char->dy, z);
		glTexCoord2f(Char->tx2, Char->ty2);
		glVertex3f(x + Char->dx, y - Char->dy, z);
		glTexCoord2f(Char->tx2, Char->ty1);
		glVertex3f(x + Char->dx, y, z);

		//Move to next character
		x += Char->dx;
	}

	//Stop rendering quads
	glEnd();
}
//*********************************************************

//End of file
