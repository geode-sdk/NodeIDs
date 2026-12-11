#include <Geode/Geode.hpp>
#include <Geode/modify/SelectArtLayer.hpp>
#include <Geode/utils/NodeIDs.hpp>

using namespace geode::prelude;
using namespace geode::node_ids;

$register_ids(SelectArtLayer) {
    if (auto artLayerBody = setIDSafe<CCLayer>(this, 0, "main-layer")) {
        setIDSafe<CCScale9Sprite>(artLayerBody, 0, "background");
        
        setIDSafe<CCLabelBMFont>(artLayerBody, 0, "title-label");

        if (m_type == SelectArtType::Ground) {
            setIDSafe<CCLabelBMFont>(artLayerBody, 1, "line-label");
        }

        if (auto artLayerMenu = setIDSafe<CCMenu>(artLayerBody, 0, "main-menu")) {
            for (auto sprite : CCArrayExt<CCSprite*>(m_artSprites)) {
                if (auto btn = sprite->getParent()) {
                    btn->setID(fmt::format("art-button-{}", btn->getTag()));
                }
            }

            setIDSafe<CCMenuItemSpriteExtra>(artLayerMenu, m_artSprites->count(), "ok-button");
            if (m_lineSprites) {
                for (auto sprite : CCArrayExt<ButtonSprite*>(m_lineSprites)) {
                    if (auto btn = sprite->getParent()) {
                        btn->setID(fmt::format("line-button-{}", btn->getTag()));
                    }
                }
            }
        }
    }
}

struct SelectArtLayerIDs : Modify<SelectArtLayerIDs, SelectArtLayer> {
    static void onModify(auto& self) {
        if (!self.setHookPriority("SelectArtLayer::init", GEODE_ID_PRIORITY)) {
            log::warn("Failed to set SelectArtLayer::init hook priority, node IDs may not work properly");
        }
    }

    bool init(SelectArtType type, int index) {
        if (!SelectArtLayer::init(type, index)) return false;

        NodeIDs::get()->provide(this);

        return true;
    }
};