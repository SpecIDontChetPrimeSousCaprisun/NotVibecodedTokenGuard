#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Window {
public:
    static bool init();
    static void mainLoop();
    
    static GLFWwindow* window;
    static double dt;
    static double lastFrame;
    static int height;
    static int width;
private:
    static void initOtherClasses();
    static void frameBufferSizeCallback(GLFWwindow*, int newWidth, int newHeight);
};
