#include <Geode/Bindings.hpp>
#include <Geode/modify/MoreVideoOptionsLayer.hpp>
#include <Geode/utils/cocos.hpp>
#include <Geode/utils/NodeIDs.hpp>

using namespace geode::prelude;
using namespace geode::node_ids;

$register_ids(MoreVideoOptionsLayer) {
    auto mainLayer = static_cast<cocos2d::CCLayer*>(this->getChildren()->objectAtIndex(0));
    mainLayer->setID("main-layer");

    setIDSafe<CCLabelBMFont>(mainLayer, 0,          "title");
#ifdef GEODE_IS_WINDOWS
    setIDSafe<CCLabelBMFont>(mainLayer, 1,          "fps-label");
#endif

    auto buttonMenu = mainLayer->getChildByType<cocos2d::CCLayer>(0);
    buttonMenu->setID("buttons-menu");

    size_t toggleIdx = 0;
#ifdef GEODE_IS_WINDOWS
    setIDSafe<CCMenuItemToggler>(buttonMenu, toggleIdx++, "vsync-toggle");
#endif
    setIDSafe<CCMenuItemToggler>(buttonMenu, toggleIdx++, "smoothfix-toggle");
#ifndef GEODE_IS_IOS
    setIDSafe<CCMenuItemToggler>(buttonMenu, toggleIdx++, "showfps-toggle");
#endif
#ifdef GEODE_IS_WINDOWS
    setIDSafe<CCMenuItemToggler>(buttonMenu, toggleIdx++, "unlockfps-toggle");
#endif

    size_t btnIdx = 0;
#ifdef GEODE_IS_WINDOWS
    setIDSafe<CCMenuItemSpriteExtra>(buttonMenu, btnIdx++, "info-vsync");
#endif
    setIDSafe<CCMenuItemSpriteExtra>(buttonMenu, btnIdx++, "info-smoothfix");
#ifndef GEODE_IS_IOS
    setIDSafe<CCMenuItemSpriteExtra>(buttonMenu, btnIdx++, "info-showfps");
#endif
#ifdef GEODE_IS_WINDOWS
    setIDSafe<CCMenuItemSpriteExtra>(buttonMenu, btnIdx++, "info-unlockfps");

    // APPLY BUTTON
    if (auto applyButton = setIDSafe<CCMenuItemSpriteExtra>(buttonMenu, btnIdx++, "apply-button")) {
        if (auto applyButtonSpr = setIDSafe<ButtonSprite>(applyButton, 0, "button-sprite")) {
            setIDSafe<CCLabelBMFont>(applyButtonSpr, 0, "apply-label");
        }
    }
#endif
    setIDSafe<CCMenuItemSpriteExtra>(buttonMenu, btnIdx++, "close");

    auto labelLayer = mainLayer->getChildByType<cocos2d::CCLayer>(1);
    labelLayer->setID("label-layer");

    size_t labelIdx = 0;
#ifdef GEODE_IS_WINDOWS
    setIDSafe<CCLabelBMFont>(labelLayer, labelIdx++, "vsync-label");
#endif
    setIDSafe<CCLabelBMFont>(labelLayer, labelIdx++, "smoothfix-label");
#ifndef GEODE_IS_IOS
    setIDSafe<CCLabelBMFont>(labelLayer, labelIdx++, "showfps-label");
#endif
#ifdef GEODE_IS_WINDOWS
    setIDSafe<CCLabelBMFont>(labelLayer, labelIdx++, "unlockfps-label");
#endif
}

struct MoreVideoOptionsLayerIDs : Modify<MoreVideoOptionsLayerIDs, MoreVideoOptionsLayer> {
    static void onModify(auto& self) {
        if (!self.setHookPriority("MoreVideoOptionsLayer::init", GEODE_ID_PRIORITY)) {
            log::warn("Failed to set MoreVideoOptionsLayer::init hook priority, node IDs may not work properly");
        }
    }

    bool init() {
        if (!MoreVideoOptionsLayer::init()) return false;

        NodeIDs::get()->provide(this);
        return true;
    }
};
