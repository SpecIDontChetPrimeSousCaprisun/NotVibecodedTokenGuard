#pragma once

#include <vector>
#include <stb/stb_truetype.h>
#include <string>

class Font {
public:
    Font(std::string path, float pixelHeight);
    virtual ~Font();

    void bake(float pixelHeight);
    unsigned int getTexture();
    int getBitmapWidth();
    int getBitmapHeight();
    stbtt_bakedchar* getCdata();
    float getHeight();
private:
    unsigned int texture;
    int ascent, descent, lineGap;
    int BITMAP_W;
    int BITMAP_H;
    float scale, height;
    stbtt_fontinfo fontInfo;
    stbtt_bakedchar cdata[96];
    std::vector<unsigned char> ttfBuffer;
};
