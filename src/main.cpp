#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
using namespace geode::prelude;

static constexpr int DECO_ID = 1;
static constexpr float STEP = 30.f;

class $modify(DecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto spr = ButtonSprite::create("Deco");
        spr->setScale(0.5f);
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(DecoEditorUI::onDeco)
        );
        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition({190.f, winSize.height - 15.f});
        this->addChild(menu, 100);
        return true;
    }

    void onDeco(CCObject*) {
        auto objs = this->getSelectedObjects();
        if (objs->count() == 0) {
            FLAlertLayer::create("Deco", "Pilih objek dulu!", "OK")->show();
            return;
        }

        std::vector<CCPoint> taken;
        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            taken.push_back(obj->getPosition());
        }
        auto isTaken = [&](CCPoint p) {
            for (auto& t : taken) {
                if (ccpDistance(t, p) < 1.f) return true;
            }
            return false;
        };

        CCPoint offsets[4] = {
            {0.f, STEP}, {0.f, -STEP}, {STEP, 0.f}, {-STEP, 0.f}
        };
        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            for (auto off : offsets) {
                auto p = obj->getPosition() + off;
                if (isTaken(p)) continue;
                taken.push_back(p);
                m_editorLayer->createObject(DECO_ID, p, false);
            }
        }
    }
};
