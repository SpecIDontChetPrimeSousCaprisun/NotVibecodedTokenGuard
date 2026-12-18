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
    static void onSizeChange();
    static void draw();
    static void blink();
private:
    static Font* font;
    static Shader* shader;
    static Shader* glichShader;
    static unsigned int VAO, VBO, glichVAO, glichVBO;
    static unsigned int FBO, glichTexture;
    static std::vector<std::vector<int>> randNums;
    static std::vector<int> randLineNums;
    static std::vector<glm::vec2> streaks;
    static std::vector<glm::vec2> topLid;
    static std::vector<glm::vec2> bottomLid;
    static glm::vec2 ogTopLid1;
    static glm::vec2 ogBottomLid1;
    static bool blinking;
    static float blinkTime;

    static CharResult getCharacter(float x, float y, int randNum, int randLineNum);
    static void blinkUpd();
};
