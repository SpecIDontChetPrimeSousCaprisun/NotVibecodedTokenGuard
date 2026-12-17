#pragma once

#include "Font.hpp"
#include "Shader.hpp"

class Background {
public:
    static void init();
    static void draw();
private:
    static Font* font;
    static Shader* shader;
    static unsigned int VAO, VBO;
};
