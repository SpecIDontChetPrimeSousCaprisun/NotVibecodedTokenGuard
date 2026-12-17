#include "Window.hpp"

int main() {
    if (!Window::init()) return 1;

    Window::mainLoop();

    return 0;
}
