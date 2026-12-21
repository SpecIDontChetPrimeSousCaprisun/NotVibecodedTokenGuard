#include <iostream>

#include "Window.hpp"
#include "Background.hpp"
#include "UIElement.hpp"
#include "TextElement.hpp"
#include "TextBox.hpp"
#include "Vault.hpp"

GLFWwindow* Window::window = nullptr;
double Window::dt = 0;
double Window::lastFrame = glfwGetTime();
int Window::width = 1600;
int Window::height = 1200;
UIElement* Window::parent = nullptr;

void Window::initOtherClasses() {
    Background::init();
    UIElement::init();
    TextElement::init();
    TextBox::init();
    Vault::init();
}

bool Window::init() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, "3dgame", NULL, NULL);

    if (window == NULL) {
	std::cout << "Failed to create GLFW window" << std::endl;
	glfwTerminate();
	return false;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
	std::cout << "Failed to initialize GLAD" << std::endl;
	return false;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glViewport(0, 0, width, height);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    initOtherClasses();

    parent = new UIElement();

    return true;
}

void Window::frameBufferSizeCallback(GLFWwindow*, int newWidth, int newHeight) {
    width = newWidth;
    height = newHeight;
    glViewport(0, 0, width, height);

    Background::onSizeChange();
}

void Window::mainLoop(void (*update)()) {
    while(!glfwWindowShouldClose(window)) {
	glfwPollEvents();    

	double currentFrame = glfwGetTime();
	dt = currentFrame - lastFrame;
	lastFrame = currentFrame;

	if (dt > 0.1) {
	    dt = 0.1;
	}

        glClear(GL_COLOR_BUFFER_BIT);

	update();
	Background::draw();
	parent->updateChildren();
	parent->drawChildren();

	glfwSwapBuffers(window);
    }

    glfwTerminate();
}
