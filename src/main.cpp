#include "Window.hpp"
#include "TextElement.hpp"
#include "Vault.hpp"

UIElement* title2Bg;
TextElement* title2;
TextElement* path; 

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

    path = new TextElement();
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

int main() {
    if (!Window::init()) return 1;

    makeTopBar();    
    makeBottomBar();

    Window::mainLoop([]() {
	title2Bg->size.x = (title2->getWorldTextSize().x / Window::width) + 0.01;
	title2Bg->position.x = 0.985f - (path->getWorldTextSize().x / Window::width);
    });

    return 0;
}
