#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
using namespace geode::prelude;

class $modify(DecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto btn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Deco"),
            this, menu_selector(DecoEditorUI::onDeco)
        );
        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition({60.f, 40.f});
        this->addChild(menu);
        return true;
    }

    void onDeco(CCObject*) {
        auto objs = this->getSelectedObjects();
        if (objs->count() == 0) {
            FLAlertLayer::create("Deco", "Pilih objek dulu!", "OK")->show();
            return;
        }
        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            m_editorLayer->createObject(1, obj->getPosition() + ccp(0.f, 30.f), false);
        }
    }
};
