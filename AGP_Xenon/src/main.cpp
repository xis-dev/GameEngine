
#include "AGP_Engine/Core/Engine.h"
#include <iostream>

#include "AGP_Engine/Core/Level.h"
#include "AGP_Engine/Core/ECS/Components/BoxCollider2D.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Resources/ResourceLoadDescriptor.h"


struct TestComponent: public AGPEngine::Component {

    TestComponent(float testParams);
    void onBegin(const AGPEngine::Level& level) override;
    void update(float deltaTime) override;
    void onDestroy() override;
};

TestComponent::TestComponent(float testParams) {
    std::cout << "Test Component Param value: " << testParams << std::endl;
}

void TestComponent::onBegin(const AGPEngine::Level& level) {
    Component::onBegin(level);
    std::cout << "Test Component: Begin" << std::endl;
}

void TestComponent::update(float deltaTime) {
    Component::update(deltaTime);
    //std::cout << "Test Component: Update" << std::endl;
}

void TestComponent::onDestroy() {
    Component::onDestroy();
    std::cout << "Test Component: Destroy" << std::endl;
}


using namespace AGPEngine;
class XenonLevel: public AGPEngine::Level {

public:
    XenonLevel() = default;
    void onGameBegin() override;
    void update(float deltaTime) override;

    ResourceHandle<Texture2D> background{};
};


void XenonLevel::onGameBegin() {
    auto* backgroundEnt = createEntity("background");
    background = Engine::GetTextureManager()->getHandle("background");
    auto* sR = backgroundEnt->addComponent<SpriteRenderer>(background);
    auto* win = Engine::GetWindow();
    backgroundEnt->transform->setScale({win->getSize().first/32, win->getSize().second/32});

    Level::onGameBegin();
}

void XenonLevel::update(float deltaTime) {
    Level::update(deltaTime);

    // auto* basicEnt = getEntity("background");
    // basicEnt->transform->rotateDegrees(10.0f * deltaTime);
//    if (auto* ent = getEntity("basic")) ent->destroy();
}

void AGPEngine::createGame() {

   Engine e{500, 500, "AGPEngine", false};

    auto* texMgr = Engine::GetTextureManager();
    auto backgroundHandle = texMgr->load("Graphics/galaxy2.bmp", {{.name = "background"}});
    auto* background = texMgr->get(backgroundHandle);
    texMgr->setTextureSamplerInfo(backgroundHandle, SamplerInfo{.xWrap = SamplerInfo::WrapType::Repeat, .yWrap = SamplerInfo::WrapType::Repeat});

    XenonLevel testLevel{};
    e.run(testLevel);
}



