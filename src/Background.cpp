#include <glad/glad.h>
#include <iostream>
#include <cstdlib>

#include "Background.hpp"
#include "Window.hpp"

Font* Background::font = nullptr;
Shader* Background::shader = nullptr;
unsigned int Background::VAO = 0;
unsigned int Background::VBO = 0;
glm::vec2 Background::ogTopLid1 = glm::vec2(0.6f, 0.075f);
glm::vec2 Background::ogBottomLid1 = glm::vec2(0.45f, 0.9f);
bool Background::blinking = false;
float Background::blinkTime = 0.0f;
std::vector<std::vector<int>> Background::randNums = {};
std::vector<glm::vec2> Background::streaks = {
    glm::vec2((rand() % 201) - 100, (rand() % 201) - 100),
    glm::vec2((rand() % 201) - 100, (rand() % 201) - 100),
    glm::vec2((rand() % 201) - 100, (rand() % 201) - 100),
    glm::vec2((rand() % 201) - 100, (rand() % 201) - 100)
};
std::vector<glm::vec2> Background::topLid = {
    glm::vec2(0.05f, 0.3f),
    Background::ogTopLid1,
    glm::vec2(0.95f, 0.45f)
};
std::vector<glm::vec2> Background::bottomLid = {
    glm::vec2(0.05f, 0.3f),
    Background::ogBottomLid1,
    glm::vec2(0.95f, 0.45f)
};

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

    if (rand() % 51 == 50) blink();
    blinkUpd();

    float x = 0.0f;
    float y = 0.0f;
    int i = 0;
    int ii = 0;

    while (y < Window::height) {
	while (randNums.size() <= i) randNums.push_back(std::vector<int>());
	while (x < Window::width) {
	    if (randNums[i].size() <= ii) {
		randNums[i].insert(randNums[i].begin() + ii, rand());
	    }

	    CharResult result = getCharacter(x, y, randNums[i][ii]);
	    int glyphIndex = result.character - 32;

	    shader->setVec3("color", result.color);
	    shader->setVec3("colorChange", result.color);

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
	    ii++;
	}

	x = 0.0f;
	y += 16;
	i++;
	ii = 0;
    }

    glBindVertexArray(0);
}

CharResult::CharResult(char character, glm::vec3 color) : character(character), color(color) {}

void getLine(double x1, double y1, double x2, double y2, double &a, double &b, double &c)
{
       // (x- p1X) / (p2X - p1X) = (y - p1Y) / (p2Y - p1Y) 
       a = y1 - y2; // Note: this was incorrectly "y2 - y1" in the original answer
       b = x2 - x1;
       c = x1 * y2 - x2 * y1;
}

double dist(double pct1X, double pct1Y, double pct2X, double pct2Y, double pct3X, double pct3Y)
{
     double a, b, c;
     getLine(pct2X, pct2Y, pct3X, pct3Y, a, b, c);
     return abs(a * pct1X + b * pct1Y + c) / sqrt(a * a + b * b);
}

glm::vec2 quadraticBezier(glm::vec2 P0, glm::vec2 P1, glm::vec2 P2, float t) {
    return ((1 - t) * (1 - t)) * P0 + 2 * (1 - t) * t * P1 + (t * t) * P2;
}

CharResult Background::getCharacter(float x, float y, int randNum) {
    double mouseX;
    double mouseY;

    glfwGetCursorPos(Window::window, &mouseX, &mouseY);

    float timeFactor = 0.35;

    glm::vec2 pos(x, y);
    glm::vec2 center(Window::width / 2, Window::height / 2);
    glm::vec2 pupilPos(center.x + (mouseX - center.x) * timeFactor, center.y + (mouseY - center.y) * timeFactor);
    float distance = glm::distance(pos, pupilPos);
    float distTopLid = 1000000.0f;
    float distBottomLid = 1000000.0f;
    float t = 0.0f;
    glm::vec2 closestTopLid = glm::vec2(0.0f);
    glm::vec2 closestBottomLid = glm::vec2(0.0f);

    std::vector<glm::vec2> realTopLid;
    std::vector<glm::vec2> realBottomLid;

    for (glm::vec2 position : topLid) {
	realTopLid.push_back(glm::vec2(position.x * Window::width, position.y * Window::height));
    }

    for (glm::vec2 position : bottomLid) {
	realBottomLid.push_back(glm::vec2(position.x * Window::width, position.y * Window::height));
    }

    while (t < 1.0f) {
	glm::vec2 topPoint = quadraticBezier(realTopLid[0], realTopLid[1], realTopLid[2], t);
	glm::vec2 bottomPoint = quadraticBezier(realBottomLid[0], realBottomLid[1], realBottomLid[2], t);
	float newTopDist = glm::distance(pos, topPoint);
	float newBottomDist = glm::distance(pos, bottomPoint);

	if (newTopDist < distTopLid) {
	    distTopLid = newTopDist;
	    closestTopLid = topPoint;
	}

	if (newBottomDist < distBottomLid) {
	    distBottomLid = newBottomDist;
	    closestBottomLid = bottomPoint;
	}

	t += 0.01f;
    }

    glm::vec3 lidColor(0.225f, 0.0f, 0.0f);
    bool forcedLine = randNum % 11 == 10;

    if (y < closestTopLid.y) { // Lids
	bool isInLine = (int)distTopLid % 101 > 50 || forcedLine; 
	return CharResult(
	    isInLine ? forcedLine ? ".;:,"[randNum % 5] : "t][lI"[randNum % 6] : " "[0],
	    lidColor
	);
    } else if (y > closestBottomLid.y) {
	bool isInLine = (int)distBottomLid % 101 > 50 || forcedLine; 
	return CharResult(
	    isInLine ? forcedLine ? ".;:,"[randNum % 5] : "t][lI"[randNum % 6] : " "[0],
	    lidColor
	);
    }

    if (distance < 100) { // Pupil
	return CharResult(
	    " "[0],
	    glm::vec3(1.0f)
	);
    } else if (distance < 130) {
	return CharResult(
	    "t][lI"[randNum % 6],
	    glm::vec3(0.4f, 0.3f, 0.3f)
	);
    } else if (distance > 300 && distance < 330) {
	return CharResult(
	    "=<][t"[randNum % 6],
	    glm::vec3(0.1f)
	);
    } 

    for (glm::vec2 streak : streaks) {
	double distFromLine = dist(x, y, pupilPos.x, pupilPos.y, pupilPos.x + streak.x, pupilPos.y + streak.y);
	float t = (distance - 130) / (300 - 130);

	if (distance > 130 && distance < 300 && distFromLine < (30 * (1 - (t * t * t))) + 5) {
	    return CharResult(
		"=<][t"[randNum % 6],
		glm::vec3(0.75f * 1 - (t * t * t), 0.3f, 0.3f)
	    );
	}
    }

    if (randNum % 101 > ((1 - (distance / (Window::width / 2))) + 0.65) * 100 && distance > 330) { // Blood
	return CharResult(
	    "AZERTYUIOPQSDFGHJKLMWXCVBN$@"[randNum % 29],
	    glm::vec3(1.0f, 0.25f, 0.25f)
	);
    }

    return CharResult(
	"AZERTYUIOPQSDFGHJKLMWXCVBN$@"[randNum % 29],
	glm::vec3(1.0f)
    );
}

void Background::blink() {
    if (blinking) return;

    blinking = true;
    blinkTime = 0.0f;
}

void Background::blinkUpd() {
    if (!blinking) return;

    blinkTime += 10.0f * Window::dt;

    if (blinkTime < 1.0f) {
	topLid[1] = ogTopLid1 + (ogBottomLid1 - ogTopLid1) * (blinkTime / 2);
	bottomLid[1] = ogBottomLid1 + (ogTopLid1 - ogBottomLid1) * (blinkTime / 2);
    } else {
	if (blinkTime > 2.0f) {
	    blinking = false;
	    topLid[1] = ogTopLid1;
	    bottomLid[1] = ogBottomLid1;
	    return;
	}

	float t = 0.5f - ((blinkTime - 1) / 2);

	topLid[1] = ogTopLid1 + (ogBottomLid1 - ogTopLid1) * t;
	bottomLid[1] = ogBottomLid1 + (ogTopLid1 - ogBottomLid1) * t;
    }
}
