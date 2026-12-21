#include "Window.hpp"
#include "TextElement.hpp"
#include "TextBox.hpp"
#include "Vault.hpp"

UIElement* title2Bg;
TextElement* title2;
TextBox* path; 
UIElement* horizontalTopLeft;
UIElement* verticalTopLeft;
UIElement* horizontalTopRight;
UIElement* verticalTopRight;
UIElement* horizontalBottomLeft;
UIElement* verticalBottomLeft;
UIElement* horizontalBottomRight;
UIElement* verticalBottomRight;
UIElement* bg;
TextElement* bgTitle;

void makeTopBar() {
    UIElement* topBar = new UIElement();
    topBar->size = glm::vec2(1.0f, 0.08f);
    topBar->color = glm::vec3(0.0f);
    topBar->transparency = 0.75f;

    UIElement* topBarBorder = new UIElement();
    topBarBorder->setParent(topBar);
    topBarBorder->color = glm::vec3(0.6f, 0.0f, 0.0f);
    topBarBorder->size = glm::vec2(1.0f, 0.05f);
    topBarBorder->position = glm::vec2(0.0f, 1.0f);

    TextElement* title = new TextElement();
    title->setParent(topBar);
    title->text = "TOKEN VAULT";
    title->position.x = 0.01f;
    title->position.y = 0.1f;
    title->size.y = 0.45f;
    title->color = glm::vec3(1.0f, 0.2f, 0.2f);

    TextElement* credits = new TextElement();
    credits->setParent(title);
    credits->text = "design by melio, code by TFAAT";
    credits->position.x = 1.0f;
    credits->position.y = 0.4f;
    credits->size.y = 0.4f;

    TextElement* types = new TextElement();
    types->setParent(title);
    types->position.y = 1.0f;
    types->text = "MULTI-TOOL // ENCRYPTED VAULT // FILE SCAN // NETWORK // LINKS // PASSWORDS";
    types->size.y = 0.35f;
    types->color = glm::vec3(124.0f, 82.0f, 53.0f) / 255.0f;

    UIElement* titleBorder = new UIElement();
    titleBorder->setParent(title);
    titleBorder->position.x = -0.035f;
    titleBorder->position.y = 0.15f;
    titleBorder->size.x = 0.03f;
    titleBorder->size.y = 0.7f;
    titleBorder->color = title->color;

    TextElement* status = new TextElement();
    status->position.x = 0.99f;
    status->anchorPoint.x = 1.0f;
    status->setParent(topBar);
    status->text = "LOCKED";
    status->position.y = 0.1f;
    status->color = title->color;
    status->size.y = 0.45f;

    TextElement* substatus = new TextElement();
    substatus->setParent(status);
    substatus->position.y = 1.0f;
    substatus->text = "VAULT SEALED";
    substatus->size.y = 0.45f;
    substatus->color = glm::vec3(124.0f, 82.0f, 53.0f) / 255.0f;
}

void makeBottomBar() {
    UIElement* bottomBar = new UIElement();
    bottomBar->position = glm::vec2(0.0f, 1.0f);
    bottomBar->anchorPoint = glm::vec2(0.0f, 1.0f);
    bottomBar->size = glm::vec2(1.0f, 0.025f);
    bottomBar->color = glm::vec3(0.15f, 0.05f, 0.05f);

    UIElement* bottomBarBorder = new UIElement();
    bottomBarBorder->setParent(bottomBar);
    bottomBarBorder->size = glm::vec2(1.0f, 0.1f);
    bottomBarBorder->color = glm::vec3(0.6f, 0.0f, 0.0f);

    path = new TextBox();
    path->setParent(bottomBar);
    path->size.y = 0.5f;
    path->position = glm::vec2(0.99f, 0.5f);
    path->anchorPoint = glm::vec2(1.0f, 0.5f);
    path->text = Vault::getVaultPath();

    title2Bg = new UIElement();
    title2Bg->setParent(bottomBar);
    title2Bg->anchorPoint = glm::vec2(1.0f, 0.5f);
    title2Bg->position.y = 0.5f;
    title2Bg->color = bottomBarBorder->color;

    title2 = new TextElement();
    title2->setParent(title2Bg);
    title2->size.y = 0.5f;
    title2->position = glm::vec2(0.5f, 0.5f);
    title2->anchorPoint = glm::vec2(0.5f, 0.5f);
    title2->text = "Token Vault by melio & TFAAT";
}

void makeBottomMenu() {
    bg = new UIElement();
    bg->anchorPoint = glm::vec2(0.5f, 1.0f);
    bg->position = glm::vec2(0.5f, 0.95f);
    bg->size = glm::vec2(0.5f, 0.175f);
    bg->color = glm::vec3(0.15f, 0.05f, 0.05f);

    UIElement* bgTitleBg = new UIElement();
    bgTitleBg->setParent(bg);
    bgTitleBg->size = glm::vec2(1.0f, 0.125f);
    bgTitleBg->color = glm::vec3(0.2f, 0.1f, 0.1f);

    UIElement* bgTitleBorder = new UIElement();
    bgTitleBorder->setParent(bgTitleBg);
    bgTitleBorder->position = glm::vec2(0.0f, 1.0f);
    bgTitleBorder->size = glm::vec2(1.0f, 0.1f);
    bgTitleBorder->color = glm::vec3(0.6f, 0.0f, 0.0f);

    bgTitle = new TextElement();
    bgTitle->setParent(bgTitleBg);
    bgTitle->size = glm::vec2(1.0f, 0.85f);
    bgTitle->text = "// INITIALIZE NEW VAULT";
    bgTitle->position = glm::vec2(0.01f, 1.0f);
    bgTitle->anchorPoint = glm::vec2(0.0f, 1.0f);

    TextElement* bgSubTitle = new TextElement();
    bgSubTitle->setParent(bgTitleBorder);
    bgSubTitle->text = "no data ever leaves this computer";
    bgSubTitle->position = glm::vec2(0.5f, 1.75f);
    bgSubTitle->size = glm::vec2(1.0f, 6.25f);
    bgSubTitle->anchorPoint.x = 0.5f;

    horizontalTopLeft = new UIElement();
    horizontalTopLeft->setParent(bg);
    horizontalTopLeft->size = glm::vec2(0.005f, 0.15f);
    horizontalTopLeft->color = glm::vec3(0.6f, 0.0f, 0.0f);

    verticalTopLeft = new UIElement();
    verticalTopLeft->setParent(bg);
    verticalTopLeft->size = glm::vec2(0.05f, 0.025f);
    verticalTopLeft->color = glm::vec3(0.6f, 0.0f, 0.0f);

    horizontalTopRight = new UIElement();
    horizontalTopRight->setParent(bg);
    horizontalTopRight->size = glm::vec2(0.005f, 0.15f);
    horizontalTopRight->color = glm::vec3(0.6f, 0.0f, 0.0f);
    horizontalTopRight->anchorPoint = glm::vec2(1.0f, 0.0f);
    horizontalTopRight->position = glm::vec2(1.0f, 0.0f);

    verticalTopRight = new UIElement();
    verticalTopRight->setParent(bg);
    verticalTopRight->size = glm::vec2(0.05f, 0.025f);
    verticalTopRight->color = glm::vec3(0.6f, 0.0f, 0.0f);
    verticalTopRight->anchorPoint = glm::vec2(1.0f, 0.0f);
    verticalTopRight->position = glm::vec2(1.0f, 0.0f);

    horizontalBottomLeft = new UIElement();
    horizontalBottomLeft->setParent(bg);
    horizontalBottomLeft->size = glm::vec2(0.005f, 0.15f);
    horizontalBottomLeft->color = glm::vec3(0.6f, 0.0f, 0.0f);
    horizontalBottomLeft->anchorPoint = glm::vec2(0.0f, 1.0f);
    horizontalBottomLeft->position = glm::vec2(0.0f, 1.0f);

    verticalBottomLeft = new UIElement();
    verticalBottomLeft->setParent(bg);
    verticalBottomLeft->size = glm::vec2(0.05f, 0.025f);
    verticalBottomLeft->color = glm::vec3(0.6f, 0.0f, 0.0f);
    verticalBottomLeft->anchorPoint = glm::vec2(0.0f, 1.0f);
    verticalBottomLeft->position = glm::vec2(0.0f, 1.0f);

    horizontalBottomRight = new UIElement();
    horizontalBottomRight->setParent(bg);
    horizontalBottomRight->size = glm::vec2(0.005f, 0.15f);
    horizontalBottomRight->color = glm::vec3(0.6f, 0.0f, 0.0f);
    horizontalBottomRight->anchorPoint = glm::vec2(1.0f, 1.0f);
    horizontalBottomRight->position = glm::vec2(1.0f, 1.0f);

    verticalBottomRight = new UIElement();
    verticalBottomRight->setParent(bg);
    verticalBottomRight->size = glm::vec2(0.05f, 0.025f);
    verticalBottomRight->color = glm::vec3(0.6f, 0.0f, 0.0f);
    verticalBottomRight->anchorPoint = glm::vec2(1.0f, 1.0f);
    verticalBottomRight->position = glm::vec2(1.0f, 1.0f);
}

int main() {
    if (!Window::init()) return 1;

    makeTopBar();    
    makeBottomBar();
    makeBottomMenu();

    Window::mainLoop([]() {
	title2Bg->size.x = (title2->getWorldTextSize().x / Window::width) + 0.01;
	title2Bg->position.x = 0.985f - (path->getWorldTextSize().x / Window::width);

	glm::vec2 bgWorldSize = bg->getWorldSize();
	glm::vec2 horizontalTopRightSize = horizontalTopRight->getWorldSize();
	glm::vec2 verticalSize = glm::vec2(horizontalTopRightSize.y, horizontalTopRightSize.x) / bgWorldSize;

	verticalTopRight->size = verticalSize;
	verticalTopLeft->size = verticalSize;
	verticalBottomRight->size = verticalSize;
	verticalBottomLeft->size = verticalSize;
    });

    return 0;
}
