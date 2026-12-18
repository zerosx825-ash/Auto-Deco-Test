#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <sstream>
#include <vector>
using namespace geode::prelude;

class $modify(DecoEditorUI, EditorUI) {
    struct Fields {
        int slot = 1;
        ButtonSprite* slotSpr = nullptr;
    };

    std::string slotKey() {
        return fmt::format("template{}", m_fields->slot);
    }

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();

        m_fields->slotSpr = ButtonSprite::create("Slot 1");
        m_fields->slotSpr->setScale(0.5f);
        auto slotBtn = CCMenuItemSpriteExtra::create(
            m_fields->slotSpr, this, menu_selector(DecoEditorUI::onSlot)
        );

        auto saveSpr = ButtonSprite::create("Save");
        saveSpr->setScale(0.5f);
        auto saveBtn = CCMenuItemSpriteExtra::create(
            saveSpr, this, menu_selector(DecoEditorUI::onSave)
        );

        auto decoSpr = ButtonSprite::create("Deco");
        decoSpr->setScale(0.5f);
        auto decoBtn = CCMenuItemSpriteExtra::create(
            decoSpr, this, menu_selector(DecoEditorUI::onDeco)
        );

        menu->addChild(slotBtn);
        menu->addChild(saveBtn);
        menu->addChild(decoBtn);
        menu->alignItemsVerticallyWithPadding(3.f);
        menu->setPosition({90.f, winSize.height / 2 + 10.f});
        this->addChild(menu, 100);
        return true;
    }

    void onSlot(CCObject*) {
        m_fields->slot = m_fields->slot % 3 + 1;
        m_fields->slotSpr->setString(
            fmt::format("Slot {}", m_fields->slot).c_str()
        );
    }

    void onSave(CCObject*) {
        auto objs = this->getSelectedObjects();
        if (objs->count() == 0) {
            FLAlertLayer::create("Save", "Pilih objek deco dulu!", "OK")->show();
            return;
        }

        CCPoint origin = ccp(0.f, 0.f);
        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            origin = origin + obj->getPosition();
        }
        origin = origin / static_cast<float>(objs->count());

        std::stringstream ss;
        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            auto p = obj->getPosition() - origin;
            ss << obj->m_objectID << "," << p.x << "," << p.y << ","
               << obj->getRotation() << "," << obj->getScale() << ";";
        }
        Mod::get()->setSavedValue<std::string>(slotKey(), ss.str());

        FLAlertLayer::create(
            "Save",
            fmt::format("Template slot {} disimpan ({} objek).",
                        m_fields->slot, objs->count()),
            "OK"
        )->show();
    }

    void onDeco(CCObject*) {
        auto data = Mod::get()->getSavedValue<std::string>(slotKey(), "");
        if (data.empty()) {
            FLAlertLayer::create("Deco", "Slot ini masih kosong. Save dulu.", "OK")->show();
            return;
        }
        auto objs = this->getSelectedObjects();
        if (objs->count() == 0) {
            FLAlertLayer::create("Deco", "Pilih blok target dulu!", "OK")->show();
            return;
        }

        struct Piece { int id; float x, y, rot, scale; };
        std::vector<Piece> pieces;
        std::stringstream ss(data);
        std::string item;
        while (std::getline(ss, item, ';')) {
            if (item.empty()) continue;
            std::stringstream is(item);
            Piece p;
            char c;
            is >> p.id >> c >> p.x >> c >> p.y >> c >> p.rot >> c >> p.scale;
            pieces.push_back(p);
        }

        for (auto target : CCArrayExt<GameObject*>(objs)) {
            for (auto& p : pieces) {
                auto o = m_editorLayer->createObject(
                    p.id, target->getPosition() + ccp(p.x, p.y), false
                );
                if (o) {
                    o->setRotation(p.rot);
                    o->setScale(p.scale);
                }
            }
        }
    }
};
