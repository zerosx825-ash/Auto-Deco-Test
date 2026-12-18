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
