#include <glad/glad.h>
#include <iostream>

#include "Window.hpp"
#include "TextElement.hpp"

Shader* TextElement::shader = nullptr;

void TextElement::init() {
    shader = new Shader("shaders/textVert.glsl", "shaders/textFrag.glsl");
}

TextElement::TextElement() : UIElement(), font(new Font("fonts/JetBrainsMonoNerd.ttf", getWorldSize().y * Window::height)) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);

    // position
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // uv
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

TextElement::~TextElement() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void TextElement::update() {
    font->bake(getWorldSize().y * Window::height);
}

void TextElement::draw() {
    glUseProgram(shader->program);

    shader->setMatrix(
	"projection",
	glm::ortho(
	    0.0f, (float)Window::width,
	    (float)Window::height, 0.0f,
	    -1.0f, 1.0f
	)
    );

    shader->setVec3("color", color);
    shader->setVec3("colorChange", color);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, font->getTexture());

    shader->setInt("tex", 0);
    shader->setFloat("transparency", 0.0f);
    shader->setFloat("rotation", 0.0f);
    shader->setVec2("pivot", glm::vec2(0.0f, 0.0f));
    shader->setVec2("resolution", glm::vec2(Window::width, Window::height));

    glBindVertexArray(VAO);

    float x = (getWorldPosition().x * Window::width) + ((getWorldSize().x * Window::width) * anchorPoint.x) - (getWorldTextSize().x * anchorPoint.x);
    float y = (getWorldPosition().y * Window::height) + ((getWorldSize().y * Window::height) / 2) + (font->getHeight() / 4);
    float startX = x;
    float startY = y;

    for (char c : text) {
	int glyphIndex = c - 32;

	stbtt_aligned_quad q;

	stbtt_GetBakedQuad(
	    font->getCdata(),
	    font->getBitmapWidth(), font->getBitmapHeight(),
	    glyphIndex,
	    &x, &y,
	    &q,
	    1
	);

	float vertices[6][4] = {
	    { q.x0, q.y0, q.s0, q.t0 },
	    { q.x1, q.y0, q.s1, q.t0 },
	    { q.x1, q.y1, q.s1, q.t1 },

	    { q.x1, q.y1, q.s1, q.t1 },
	    { q.x0, q.y1, q.s0, q.t1 },
	    { q.x0, q.y0, q.s0, q.t0 }
	};

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

	glDrawArrays(GL_TRIANGLES, 0, 6);
    }

    textSize = glm::vec2(x - startX, y - startY);
    size.x = getTextSize().x;

    glBindVertexArray(0);
}

glm::vec2 TextElement::getTextSize() {
    glm::vec2 relativeSize = textSize / glm::vec2(Window::width, Window::height);

    if (!getParent()) return relativeSize;
    else return relativeSize * getParent()->getWorldSize();
}

glm::vec2 TextElement::getWorldTextSize() {
    return textSize;
}
