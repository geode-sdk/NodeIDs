#include <typeindex>

#include <Geode/Geode.hpp>
#include <Geode/modify/SetupPulsePopup.hpp>
#include <Geode/utils/NodeIDs.hpp>

using namespace geode::prelude;
using namespace geode::node_ids;

$register_ids(SetupPulsePopup) {
    setIDSafe<ConfigureHSVWidget>(this, 0, "hsv-widget");
    setIDSafe<CCLabelBMFont>(this, 0, "hsv-color-id-label");
    size_t scale9Idx = 0;
    size_t labelIdx = 0;
    size_t sliderIdx = 0;
    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "background");

    auto menu = setIDSafe<CCMenu>(m_mainLayer, 0, "menu");
    if (menu) {
        size_t buttonIdx = 0;
        size_t toggleIdx = 0;
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "ok-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "info-button");

        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "channel-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "group-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "channel-or-group-id-left-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "channel-or-group-id-right-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "channel-or-group-id-next-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "channel-or-group-id-search-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "special-color-select-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "color-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "hsv-button");

        setIDSafe<CCMenuItemToggler>(menu, toggleIdx++, "touch-trigger-toggle");
        setIDSafe<CCMenuItemToggler>(menu, toggleIdx++, "spawn-trigger-toggle");
        setIDSafe<CCMenuItemToggler>(menu, toggleIdx++, "multi-trigger-toggle");
        setIDSafe<CCMenuItemToggler>(menu, toggleIdx++, "exclusive-toggle");
        setIDSafe<CCMenuItemToggler>(menu, toggleIdx++, "main-only-toggle");
        setIDSafe<CCMenuItemToggler>(menu, toggleIdx++, "detail-only-toggle");
        setIDSafe<CCMenuItemToggler>(menu, toggleIdx++, "static-hsv-toggle");

        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "copy-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "paste-button");

        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "hsv-color-id-left-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "hsv-color-id-right-button");
        setIDSafe<CCMenuItemSpriteExtra>(menu, buttonIdx++, "hsv-special-color-select-button");
    }

    size_t inputIdx = 0;
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "title-label");

    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "fade-in-label");
    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "fade-in-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "fade-in-input");
    setIDSafe<Slider>(m_mainLayer, sliderIdx++, "fade-in-slider");

    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "hold-label");
    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "hold-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "hold-input");
    setIDSafe<Slider>(m_mainLayer, sliderIdx++, "hold-slider");

    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "fade-out-label");
    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "fade-out-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "fade-out-input");
    setIDSafe<Slider>(m_mainLayer, sliderIdx++, "fade-out-slider");

    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "target-type-label");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "channel-or-group-id-label");

    setIDSafe<IDNameInput>(m_mainLayer, 0, "id-name-input");

    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "channel-or-group-id-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "channel-or-group-id-input");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "channel-or-group-id-shadow");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "channel-or-group-id-name");

    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "pulse-mode-label");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "touch-triggered-label");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "spawn-triggered-label");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "multi-triggered-label");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "exclusive-label");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "main-only-label");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "detail-only-label");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "static-hsv-label");

    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "color-picker-background");
    setIDSafe<CCControlColourPicker>(m_mainLayer, 0, "color-picker");

    setIDSafe<CCSprite>(m_mainLayer, 0, "new-color-preview-sprite");
    setIDSafe<CCSprite>(m_mainLayer, 1, "old-color-preview-sprite");

    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "red-label");
    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "red-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "red-input");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "green-label");
    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "green-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "green-input");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "blue-label");
    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "blue-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "blue-input");
    setIDSafe<CCLabelBMFont>(m_mainLayer, labelIdx++, "hex-label");
    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "hex-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "hex-input");

    setIDSafe<CCScale9Sprite>(m_mainLayer, scale9Idx++, "hsv-color-id-background");
    setIDSafe<CCTextInputNode>(m_mainLayer, inputIdx++, "hsv-color-id-input");
}

struct SetupPulsePopupIDs: Modify<SetupPulsePopupIDs, SetupPulsePopup> {
    static void onModify(auto& self) {
        if (!self.setHookPriority("SetupPulsePopup::init", GEODE_ID_PRIORITY)) {
            log::warn(
                "Failed to set SetupPulsePopup::init hook priority, node IDs "
                "may not work properly"
            );
        }
    }

    bool init(EffectGameObject* object, CCArray* objects) {
        if (!SetupPulsePopup::init(object, objects)) {
            return false;
        }

        NodeIDs::get()->provide(this);

        return true;
    }
};
