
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
class BasicLevel: public AGPEngine::Level {

public:
    BasicLevel(const ResourceHandle<Texture2D>& p): plankton(p) {}
    void onGameBegin() override;
    void update(float deltaTime) override;

    ResourceHandle<Texture2D> plankton{};
};


void BasicLevel::onGameBegin() {
    createEntity("basic");
    auto* basicEnt = getEntity("basic");
    plankton = Engine::GetTextureManager()->getHandle("plankton");
    basicEnt->addComponent<AGPEngine::SpriteRenderer>(plankton);
    basicEnt->addComponent<TestComponent>(1.0f);

    Level::onGameBegin();
}

void BasicLevel::update(float deltaTime) {
    Level::update(deltaTime);

    auto* basicEnt = getEntity("basic");
    basicEnt->transform->rotateDegrees(10.0f * deltaTime);
//    if (auto* ent = getEntity("basic")) ent->destroy();
}

void AGPEngine::createGame() {
   Engine e{500, 500, "AGPEngine", false};

    auto* texMgr = Engine::GetTextureManager();
    //auto planktonHandle = texMgr->load(std::string(TEXTURES_DIR) + "plankton.jpg");
    auto secondPlankton = texMgr->load(std::string(TEXTURES_DIR) + "plankton.jpg",{{.name = "plankton"}, {}, {}});
    BasicLevel testLevel{secondPlankton};
    e.run(testLevel);
}



