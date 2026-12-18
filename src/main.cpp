#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <sstream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace geode::prelude;

static std::string slotName(int i) {
    auto n = Mod::get()->getSavedValue<std::string>(fmt::format("name_{}", i), "");
    if (!n.empty()) return n;
    bool has = !Mod::get()->getSavedValue<std::string>(
        fmt::format("tpl2_slot{}", i), ""
    ).empty();
    return has ? fmt::format("Template {}", i) : std::string("(kosong)");
}

class NamePopup : public Popup {
protected:
    TextInput* m_input = nullptr;
    std::function<void(std::string)> m_onOk;

    bool init(std::string title, std::string initial,
              std::function<void(std::string)> onOk) {
        if (!Popup::init(260.f, 130.f)) return false;
        this->setTitle(title.c_str());
        m_onOk = std::move(onOk);

        m_input = TextInput::create(200.f, "Nama template");
        m_input->setMaxCharCount(20);
        m_input->setString(initial);
        m_mainLayer->addChildAtPosition(m_input, Anchor::Center, ccp(0.f, 5.f));

        auto spr = ButtonSprite::create("OK");
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(NamePopup::onOk)
        );
        m_buttonMenu->addChildAtPosition(btn, Anchor::Bottom, ccp(0.f, 25.f));
        return true;
    }

    void onOk(CCObject*) {
        auto cb = m_onOk;
        std::string name = m_input->getString();
        this->keyBackClicked();
        cb(name);
    }

public:
    static void open(std::string title, std::string initial,
                     std::function<void(std::string)> onOk) {
        auto p = new NamePopup();
        if (p->init(std::move(title), std::move(initial), std::move(onOk))) {
            p->autorelease();
            p->show();
            return;
        }
        delete p;
    }
};

class SlotPopup : public Popup {
protected:
    std::function<void(int)> m_onPick;
    int m_count = 5;

    bool init(std::function<void(int)> onPick) {
        m_onPick = std::move(onPick);
        m_count = std::clamp(
            Mod::get()->getSavedValue<int>("slot_count", 5), 1, 12
        );
        int rows = (m_count + 1) / 2;
        if (!Popup::init(320.f, 100.f + rows * 30.f)) return false;
        this->setTitle("Pilih Template");

        for (int i = 1; i <= m_count; i++) {
            int idx = i - 1;
            int row = idx / 2;
            int col = idx % 2;
            auto name = slotName(i);
            if (name.size() > 12) name = name.substr(0, 12);
            auto label = fmt::format("{}. {}", i, name);
            auto spr = ButtonSprite::create(
                label.c_str(), 130, true, "bigFont.fnt",
                "GJ_button_01.png", 25.f, 0.5f
            );
            auto btn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(SlotPopup::onSlot)
