#include "Window.hpp"

int main() {
    if (!Window::init()) return 1;

    UIElement* topBar = new UIElement();
    topBar->size = glm::vec2(1.0f, 0.1f);
    topBar->color = glm::vec3(0.0f);
    topBar->transparency = 0.75f;

    UIElement* topBarBorder = new UIElement();
    topBarBorder->setParent(topBar);
    topBarBorder->color = glm::vec3(0.6f, 0.0f, 0.0f);
    topBarBorder->size = glm::vec2(1.0f, 0.05f);
    topBarBorder->position = glm::vec2(0.0f, 1.0f);

    Window::mainLoop();

    return 0;
}
