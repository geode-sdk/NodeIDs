#include <Geode/Geode.hpp>
#include <Geode/modify/CommentOptionsPopup.hpp>
#include <Geode/utils/NodeIDs.hpp>

using namespace geode::prelude;
using namespace geode::node_ids;

$register_ids(CommentOptionsPopup) {
    if (m_comment->m_commentDeleted || !this->m_mainLayer) return;

    this->m_mainLayer->setID("main-layer");

	setIDs(
        this->m_mainLayer,
        0,
        "background",
        "report-menu",
        "username-label",
        "date-label",
        "comment-text-area-label"
    );

    if (auto reportMenu = this->m_mainLayer->getChildByID("report-menu")) {
        size_t menuIdx = 0;
        setIDs(
            reportMenu,
            menuIdx,
            "close-button",
            "copy-comment-button",
            "report-comment-button"
        );

        auto closeButton = reportMenu->getChildByID("close-button");
        auto copyCommentButton = reportMenu->getChildByID("copy-comment-button");
        auto reportCommentButton = reportMenu->getChildByID("report-comment-button");
        auto background = this->m_mainLayer->getChildByID("background");

        if (!closeButton || !copyCommentButton || !reportCommentButton || !background) return;

        auto winSize = CCDirector::get()->getWinSize();

        auto closeBtnMenu = CCMenu::create();
        closeBtnMenu->setID("close-menu");
        closeBtnMenu->setContentSize(closeButton->getContentSize());
        closeBtnMenu->ignoreAnchorPointForPosition(false);
        closeBtnMenu->setPosition({winSize.width - 142.f, winSize.height + 73.f});
        this->m_mainLayer->addChild(closeBtnMenu);
        
        switchToMenu(closeButton, closeBtnMenu);

        auto copyCommentMenu = CCMenu::create();
        copyCommentMenu->setID("copy-comment-menu");
        copyCommentMenu->setContentSize(copyCommentButton->getContentSize());
        copyCommentMenu->setContentHeight(background->getContentHeight() - 15.f);
        copyCommentMenu->ignoreAnchorPointForPosition(false);
        copyCommentMenu->setPosition({winSize.width + 132.f, winSize.height + 78.f});
        copyCommentMenu->setLayout(
            ColumnLayout::create()
                ->setAxisReverse(true)
                ->setAxisAlignment(AxisAlignment::Start)
        );
        this->m_mainLayer->addChild(copyCommentMenu);
        
        switchToMenu(copyCommentButton, copyCommentMenu);

        reportMenu->ignoreAnchorPointForPosition(false);
        reportMenu->setLayout(
            RowLayout::create()
                ->setAxisReverse(true)
        );
        reportMenu->setContentWidth(background->getContentWidth() - 15.f);
    }
}

struct CommentOptionsPopupIDs : Modify<CommentOptionsPopupIDs, CommentOptionsPopup> {
    static void onModify(auto& self) {
        if (!self.setHookPriority("CommentOptionsPopup::init", GEODE_ID_PRIORITY)) {
            log::warn("Failed to set CommentOptionsPopup::init hook priority, node IDs may not work properly");
        }
    }

    bool init(GJComment* comment, bool p1) {
        if (!CommentOptionsPopup::init(comment, p1)) return false;
        
        NodeIDs::get()->provide(this);
        
        return true;
    }
};