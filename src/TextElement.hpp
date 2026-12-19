#pragma once

#include <string>

#include "UIElement.hpp"
#include "Font.hpp"

class TextElement : public UIElement {
public:
    TextElement();
    virtual ~TextElement();

    static void init();

    glm::vec2 getTextSize();
    glm::vec2 getWorldTextSize();

    std::string text = "Hello, World!";
    Font* font;
protected:
    virtual void update() override;
    virtual void draw() override;
private:
    static Shader* shader;

    unsigned int VAO, VBO;
    glm::vec2 textSize = glm::vec2(0.0f);
};
