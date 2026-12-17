#include <glad/glad.h>
#include <iostream>

#include "Background.hpp"
#include "Window.hpp"

Font* Background::font = nullptr;
Shader* Background::shader = nullptr;
unsigned int Background::VAO = 0;
unsigned int Background::VBO = 0;

void Background::init() {
    font = new Font("fonts/JetBrainsMonoNerd.ttf", 16.0f);
    shader = new Shader("shaders/textVert.glsl", "shaders/textFrag.glsl");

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

    glBindVertexArray(0);
}

void Background::draw() {
    glUseProgram(shader->program);
    
    shader->setMatrix(
	"projection",
	glm::ortho(
	    0.0f, (float)Window::width,
	    (float)Window::height, 0.0f,
	    -1.0f, 1.0f
	)
    );

    shader->setVec3("colorChange", glm::vec3(1.0f, 1.0f, 1.0f));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, font->getTexture());

    shader->setInt("tex", 0);
    shader->setFloat("transparency", 0.0f);
    shader->setFloat("rotation", 0.0f);
    shader->setVec2("pivot", glm::vec2(0.0f, 0.0f));
    shader->setVec2("resolution", glm::vec2(Window::width, Window::height));

    glBindVertexArray(VAO);

    float x = 0.0f;
    float y = 0.0f;

    while (y < Window::height) {
	while (x < Window::width) {
	    CharResult result = getCharacter(x, y);
	    int glyphIndex = result.character - 32;

	    shader->setVec3("color", result.color);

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

	x = 0.0f;
	y += 16;
    }

    glBindVertexArray(0);
}

CharResult::CharResult(char character, glm::vec3 color) : character(character), color(color) {}

CharResult Background::getCharacter(float x, float y) {
    double mouseX;
    double mouseY;

    glfwGetCursorPos(Window::window, &mouseX, &mouseY);

    float timeFactor = 0.35;

    glm::vec2 pos(x, y);
    glm::vec2 center(Window::width / 2, Window::height / 2);
    glm::vec2 pupilPos(center.x + (mouseX - center.x) * timeFactor, center.y + (mouseY - center.y) * timeFactor);

    if (glm::distance(pos, pupilPos) < 100) {
	return CharResult(
	    " "[0],
	    glm::vec3(1.0f)
	);
    }

    return CharResult(
	"$"[0],
	glm::vec3(1.0f)
    );
}
