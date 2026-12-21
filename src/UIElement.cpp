#include <glad/glad.h>
#include <iostream>

#include "UIElement.hpp"
#include "Window.hpp"

Shader* UIElement::shader = nullptr;

void UIElement::init() {
    shader = new Shader("shaders/vert.glsl", "shaders/frag.glsl");
}

UIElement::UIElement() {
    float vertices[] = {
      // positions   // UVs
      0.0f, 0.0f,    0.0f, 0.0f,
      1.0f, 0.0f,    1.0f, 0.0f,
      1.0f, 1.0f,    1.0f, 1.0f,

      1.0f, 1.0f,    1.0f, 1.0f,
      0.0f, 1.0f,    0.0f, 1.0f,
      0.0f, 0.0f,    0.0f, 0.0f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    // position
    glVertexAttribPointer(
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),
        (void*)0
    );
    glEnableVertexAttribArray(0);

    // UV
    glVertexAttribPointer(
        1,
        2,
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),
        (void*)(2 * sizeof(float))
    );
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    setParent(Window::parent);
}

UIElement::~UIElement() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void UIElement::unparent() {
    if (!parent) return;

    for (auto it = parent->children.begin(); it < parent->children.end(); ) {
	if (*it == this) {
	    it = parent->children.erase(it);
	    break;
	} else it++;
    }

    parent = nullptr;
}

void UIElement::setParent(UIElement* newParent) {
    unparent();

    if (!newParent) return;

    parent = newParent;
    parent->children.push_back(this);
}

UIElement* UIElement::getParent() {
    return parent;
}

std::vector<UIElement*> UIElement::getChildren() {
    return children;
}

void UIElement::updateChildren() {
    updateWorldCoordinates();

    for (UIElement* child : children) {
	child->update();
    }

    for (UIElement* child : children) {
	child->updateChildren();
    }
}

void UIElement::drawChildren() {
    if (!visible) return;

    for (UIElement* child : children) {
	child->draw();
    }

    for (UIElement* child : children) {
	child->drawChildren();
    }
}

void UIElement::updateWorldCoordinates() {
    if (!parent) { 
	worldPosition = position + worldSize * -anchorPoint;
	worldSize = size;

	return;
    }

    worldSize = parent->getWorldSize() * size;
    worldPosition = (parent->getWorldPosition() + parent->getWorldSize() * position) + worldSize * -anchorPoint;
}

glm::vec2 UIElement::getWorldPosition() {
    return worldPosition;
}

glm::vec2 UIElement::getWorldSize() {
    return worldSize;
}

void UIElement::update() {}
void UIElement::draw() {
    if (!visible) return;

    glUseProgram(shader->program);

    glm::mat4 model = glm::mat4(1.0f);

    model = glm::translate(
	model,
	glm::vec3(getWorldPosition() * glm::vec2(Window::width, Window::height), 0.0f)
    );

    model = glm::scale(
	model,
	glm::vec3(getWorldSize() * glm::vec2(Window::width, Window::height), 1.0f)
    );

    glm::mat4 projection = glm::ortho(
	0.0f,
	(float)Window::width,
	(float)Window::height,
	0.0f,
	-1.0f,
	1.0f
    );

    shader->setMatrix("model", model);
    shader->setMatrix("projection", projection);
    shader->setVec3("color", color);
    shader->setFloat("transparency", transparency);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}
