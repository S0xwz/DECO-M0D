#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <cmath>
#include <set>
#include <vector>

using namespace geode::prelude;

class $modify(DecoPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorPauseLayer::init(editor)) return false;

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Dekoruj"), this,
            menu_selector(DecoPauseLayer::onDecorate)
        );
        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition({ CCDirector::get()->getWinSize().width / 2, 30.f });
        this->addChild(menu, 100);
        return true;
    }

    void onDecorate(CCObject*) {
        auto cell = [](CCPoint p) {
            return std::make_pair(
                static_cast<int>(std::floor(p.x / 30.f)),
                static_cast<int>(std::floor(p.y / 30.f))
            );
        };

        // najpierw spisujemy obiekty, bo dodawanie zmienia liste
        std::set<std::pair<int, int>> taken;
        std::vector<CCPoint> blocks;
        for (auto obj : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            auto pos = obj->getPosition();
            taken.insert(cell(pos));
            if (obj->m_objectType == GameObjectType::Solid) blocks.push_back(pos);
        }

        int added = 0;
        int i = 0;
        auto place = [&](int id, CCPoint pos) {
            if (!taken.insert(cell(pos)).second) return; // miejsce zajete
            if (m_editorLayer->createObject(id, pos, false)) added++;
        };

        for (auto pos : blocks) {
            // ID dekoracji: 15, 16, 17 = slupki, 41 = lancuch
            if (i % 3 == 0) place(15 + (i / 3) % 3, pos + ccp(0.f, 30.f));
            if (i % 4 == 0 && pos.y > 45.f) place(41, pos - ccp(0.f, 30.f));
            i++;
        }

        FLAlertLayer::create(
            "Dekorator", fmt::format("Dodano {} dekoracji.", added), "OK"
        )->show();
    }
};
