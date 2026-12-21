#include <iostream>

#include "TextBox.hpp"
#include "Window.hpp"

std::vector<TextBox*> TextBox::textBoxes;

void TextBox::init() {
    glfwSetCharCallback(Window::window,
    [](GLFWwindow*, unsigned int codepoint) {
	for (TextBox* textbox : textBoxes) {
	    if (!textbox->focused) continue;
	    textbox->text += static_cast<char>(codepoint);
	    std::cout << textbox->text << "\n";
	}
    });

    glfwSetKeyCallback(Window::window,
    [](GLFWwindow*, int key, int, int action, int) {
	if (key == GLFW_KEY_BACKSPACE && action == GLFW_PRESS) {
	    for (TextBox* textbox : textBoxes) {
		if (!textbox->focused) continue;
		if (textbox->text.empty()) continue;
		textbox->text.pop_back();
	    }
	} else if (key == GLFW_KEY_ENTER && action == GLFW_PRESS) {
	    for (TextBox* textbox : textBoxes) {
		if (!textbox->focused) continue;
		textbox->focused = false;
	    }
	}
    });
}

TextBox::TextBox() : TextElement() {
    textBoxes.push_back(this);
}

void TextBox::update() {
    font->bake(getWorldSize().y * Window::height);

    double mouseX;
    double mouseY;

    glfwGetCursorPos(Window::window, &mouseX, &mouseY);

    glm::vec2 worldPos = getWorldPosition() * glm::vec2(Window::width, Window::height);
    glm::vec2 worldSize = getWorldSize() * glm::vec2(Window::width, Window::height);

    if (glfwGetMouseButton(Window::window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
	focused = mouseX >= worldPos.x &&
		  mouseX <= worldPos.x + worldSize.x &&
		  mouseY >= worldPos.y &&
		  mouseY <= worldPos.y + worldSize.y 
    }
}
