#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <sstream>
#include <vector>
#include <algorithm>
using namespace geode::prelude;

class $modify(DecoEditorUI, EditorUI) {
    struct Fields {
        int slot = 1;
        ButtonSprite* slotSpr = nullptr;
    };

    std::string slotKey() {
        return fmt::format("tpl2_slot{}", m_fields->slot);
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
        menu->setPosition({130.f, winSize.height / 2 + 10.f});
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

        float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            auto p = obj->getPosition();
            minX = std::min(minX, p.x);
            maxX = std::max(maxX, p.x);
            minY = std::min(minY, p.y);
            maxY = std::max(maxY, p.y);
        }
        CCPoint origin = ccp((minX + maxX) / 2.f, (minY + maxY) / 2.f);

        std::stringstream ss;
        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            auto p = obj->getPosition() - origin;
            ss << obj->m_objectID << "," << p.x << "," << p.y << ","
               << obj->getRotation() << ","
               << obj->m_scaleX << "," << obj->m_scaleY << ","
               << (obj->m_isFlipX ? 1 : 0) << ","
               << (obj->m_isFlipY ? 1 : 0) << ";";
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

        struct Piece { int id; float x, y, rot, sx, sy; int fx, fy; };
        std::vector<Piece> pieces;
        std::stringstream ss(data);
        std::string item;
        while (std::getline(ss, item, ';')) {
            if (item.empty()) continue;
            std::stringstream is(item);
            Piece p;
            char c;
            is >> p.id >> c >> p.x >> c >> p.y >> c >> p.rot >> c
               >> p.sx >> c >> p.sy >> c >> p.fx >> c >> p.fy;
            pieces.push_back(p);
        }

        for (auto target : CCArrayExt<GameObject*>(objs)) {
            for (auto& p : pieces) {
                auto o = m_editorLayer->createObject(
                    p.id, target->getPosition() + ccp(p.x, p.y), false
                );
                if (o) {
                    o->setRotation(p.rot);
                    o->updateCustomScaleX(p.sx);
                    o->updateCustomScaleY(p.sy);
                    o->setFlipX(p.fx == 1);
                    o->setFlipY(p.fy == 1);
                }
            }
        }
    }
};
