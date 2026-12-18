#pragma once

#include <vector>

#include "Font.hpp"
#include "Shader.hpp"

struct CharResult {
    CharResult(char character, glm::vec3 color);

    char character;
    glm::vec3 color;
};

class Background {
public:
    static void init();
    static void draw();
private:
    static Font* font;
    static Shader* shader;
    static unsigned int VAO, VBO;
    static std::vector<std::vector<int>> randNums;
    static std::vector<glm::vec2> streaks;
    static std::vector<glm::vec2> topLid;
    static std::vector<glm::vec2> bottomLid;

    static CharResult getCharacter(float x, float y, int randNum);
};
