#pragma once

#include <vector>

#include "Shader.hpp"

class UIElement {
public:
    UIElement();
    virtual ~UIElement();

    static void init();

    void drawChildren();
    void updateChildren();
    UIElement* getParent();
    std::vector<UIElement*> getChildren();
    void setParent(UIElement* parent);
    void unparent();
    glm::vec2 getWorldPosition();
    glm::vec2 getWorldSize();

    glm::vec2 position = glm::vec2(0.0f);
    glm::vec2 size = glm::vec2(1.0f);
    glm::vec3 color = glm::vec3(1.0f);
    glm::vec2 anchorPoint = glm::vec2(0.0f);
    float transparency = 0.0f;
    bool visible = true;
protected:
    virtual void update();
    virtual void draw();
private:
    static Shader* shader;

    void updateWorldCoordinates();

    unsigned int VAO, VBO;
    UIElement* parent = nullptr;
    std::vector<UIElement*> children;
    glm::vec2 worldPosition = glm::vec2(0.0f);
    glm::vec2 worldSize = glm::vec2(0.0f);
};
