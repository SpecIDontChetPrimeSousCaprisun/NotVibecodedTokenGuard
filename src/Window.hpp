#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "UIElement.hpp"

class Window {
public:
    static bool init();
    static void mainLoop(void (*update)());
    
    static GLFWwindow* window;
    static double dt;
    static double lastFrame;
    static int height;
    static int width;
    static UIElement* parent;
private:
    static void initOtherClasses();
    static void frameBufferSizeCallback(GLFWwindow*, int newWidth, int newHeight);
};
