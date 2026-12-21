#pragma once

#include <vector>

#include "TextElement.hpp"

class TextBox : public TextElement {
public:
    TextBox();

    static void init();
protected:
    virtual void update() override;
private:
    static std::vector<TextBox*> textBoxes;

    bool focused = false;
};
