#include <glad/glad.h>
#include <fstream>
#include <iostream>

#include "Font.hpp"

Font::Font(std::string path, float pixelHeight) {
    std::ifstream file(path, std::ios::binary);

    if (!file) {
	std::cerr << "File at path: " << path << " doesn't exist!\n";
	exit(1);
    }

    ttfBuffer = std::vector<unsigned char>(
	std::istreambuf_iterator<char>(file),
	{}
    );

    bake(pixelHeight);
}

void Font::bake(float pixelHeight) {
    BITMAP_W = std::max(512, (int)pixelHeight * 16);
    BITMAP_H = std::max(512, (int)pixelHeight * 16);

    unsigned char* bitmap = new unsigned char[BITMAP_W * BITMAP_H];

    int result = stbtt_BakeFontBitmap(
	ttfBuffer.data(), 0, pixelHeight,
	bitmap, BITMAP_W, BITMAP_H,
	32, 96, cdata
    );

    if (result <= 0) {
	std::cout << "Font bitmap too small, " << -result << " glyphs didn't fit\n";
    }

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexImage2D(
	GL_TEXTURE_2D, 0, GL_RED,
	BITMAP_W, BITMAP_H, 0,
	GL_RED, GL_UNSIGNED_BYTE, bitmap
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    delete[] bitmap;

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); 

    if (!stbtt_InitFont(
	&fontInfo,
	ttfBuffer.data(),
	stbtt_GetFontOffsetForIndex(
	    ttfBuffer.data(),
	    0
	)))
    {
	std::cerr << "Failed to init font!\n";
	exit(1);
    }

    stbtt_GetFontVMetrics(
	&fontInfo,
	&ascent,
	&descent,
	&lineGap
    );

    scale = stbtt_ScaleForPixelHeight(&fontInfo, pixelHeight); 
    height = (ascent - descent) * scale;

    glBindTexture(GL_TEXTURE_2D, 0);
}

Font::~Font() {
    glDeleteTextures(1, &texture);
}

unsigned int Font::getTexture() {
    return texture;
}

int Font::getBitmapWidth() {
    return BITMAP_W;
}

int Font::getBitmapHeight() {
    return BITMAP_H;
}

stbtt_bakedchar* Font::getCdata() {
    return cdata;
}

float Font::getHeight() {
    return height;
}
