#include <Geode/Geode.hpp>
#include <Geode/modify/CommentOptionsPopup.hpp>
#include <Geode/utils/NodeIDs.hpp>

using namespace geode::prelude;
using namespace geode::node_ids;

$register_ids(CommentOptionsPopup) {
    if (!this->m_comment || this->m_comment->m_commentDeleted || !this->m_mainLayer) return;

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
        setIDs(
            reportMenu,
            0,
            "close-button",
            "copy-comment-button"
        );
        
        int ownAccountID = GJAccountManager::sharedState()->m_accountID;
        bool isOwnComment = (this->m_comment->m_userScore && this->m_comment->m_userScore->m_accountID == ownAccountID) || (this->m_comment->m_accountID == ownAccountID);

        if (isOwnComment) {
            setIDs(
                reportMenu,
                2,
                "report-comment-button"
            );
        }

        auto closeButton = reportMenu->getChildByID("close-button");
        auto copyCommentButton = reportMenu->getChildByID("copy-comment-button");
        auto reportCommentButton = reportMenu->getChildByID("report-comment-button");
        auto background = this->m_mainLayer->getChildByID("background");

        if (!closeButton || !copyCommentButton || !background) return;
        if (!reportCommentButton && !isOwnComment) log::warn("Report Button node was not in its expected place for a comment that was not your own! Node IDs may be incorrect!");

        auto winSizeHalved = CCDirector::get()->getWinSize() / 2.f;

        auto closeBtnMenu = CCMenu::create();
        closeBtnMenu->setID("close-menu");
        closeBtnMenu->setContentSize(closeButton->getContentSize());
        closeBtnMenu->ignoreAnchorPointForPosition(false);
        closeBtnMenu->setPosition({winSizeHalved.width - 142.f, winSizeHalved.height + 73.f});
        
        switchToMenu(closeButton, closeBtnMenu);
        closeBtnMenu->setLayout(RowLayout::create());
        closeBtnMenu->setLayout(nullptr);
        this->m_mainLayer->addChild(closeBtnMenu);

        auto copyCommentMenu = CCMenu::create();
        copyCommentMenu->setID("copy-comment-menu");
        copyCommentMenu->setAnchorPoint({0.5f, 1.f});
        copyCommentMenu->setContentSize(copyCommentButton->getContentSize());
        copyCommentMenu->setContentHeight(background->getContentHeight() - 15.f);
        copyCommentMenu->ignoreAnchorPointForPosition(false);
        copyCommentMenu->setPosition({winSizeHalved.width + 132.f, winSizeHalved.height + 78.f});
        
        switchToMenu(copyCommentButton, copyCommentMenu);
        copyCommentMenu->setLayout(
            ColumnLayout::create()
                ->setAxisReverse(true)
                ->setAxisAlignment(AxisAlignment::End)
        );
        this->m_mainLayer->addChild(copyCommentMenu);

        reportMenu->ignoreAnchorPointForPosition(false);
        reportMenu->setContentWidth(background->getContentWidth() - 15.f);
        reportMenu->setContentHeight(30.f);
        reportMenu->setLayout(
            RowLayout::create()
                ->setAxisReverse(true)
        );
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
