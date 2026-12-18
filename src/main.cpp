#include "Window.hpp"

int main() {
    if (!Window::init()) return 1;

    UIElement* test = new UIElement();

    Window::mainLoop();

    return 0;
}
