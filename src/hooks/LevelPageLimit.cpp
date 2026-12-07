
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/LevelTools.hpp>

#include "../data/LevelInfo.hpp"

using namespace geode::prelude;

class $modify(ExtremeLevelSelectLayer, LevelSelectLayer) {
    bool init(int pageID) {
        if (!LevelSelectLayer::init(pageID)) {
            return false;
        }

        auto* scroll = m_scrollLayer;
        if (!scroll || !scroll->m_dynamicObjects ||
            !scroll->m_dots || !scroll->m_pages) {
            log::error("Extreme Mode: selector arrays unavailable");
            return true;
        }

        auto* newLevels = CCArray::create();
        if (!newLevels) {
            return true;
        }

        // Load custom levels using their exclusive IDs.
        for (int i = 0; i < EXTREME_LEVEL_COUNT; ++i) {
            const auto& info = EXTREME_LEVELS[i];

            auto* level = LevelTools::getLevel(info.id, true);
            if (!level) {
                log::error("Extreme Mode: failed to load level {}", info.id);
                return true;
            }

            newLevels->addObject(level);
        }

        // Native Coming Soon entry.
        auto* comingSoon = GJGameLevel::create();
        if (!comingSoon) {
            return true;
        }

        comingSoon->setLevelID(-1);
        comingSoon->m_levelName = "Coming Soon";
        newLevels->addObject(comingSoon);

        auto* dotBatch =
            CCSpriteBatchNode::create("smallDot.png", newLevels->count());

        if (!dotBatch) {
            return true;
        }

        for (unsigned int i = 0; i < scroll->m_dots->count(); ++i) {
            auto* dot = static_cast<CCSprite*>(
                scroll->m_dots->objectAtIndex(i)
            );

            if (dot) {
                dot->removeFromParent();
            }
        }

        scroll->m_dots->removeAllObjects();
        scroll->m_dynamicObjects->removeAllObjects();

        for (unsigned int i = 0; i < newLevels->count(); ++i) {
            scroll->m_dynamicObjects->addObject(
                newLevels->objectAtIndex(i)
            );
        }

        scroll->addChild(dotBatch, 5);

        for (unsigned int i = 0; i < newLevels->count(); ++i) {
            auto* dot = CCSprite::create("smallDot.png");
            if (!dot) {
                return true;
            }

            dotBatch->addChild(dot);
            scroll->m_dots->addObject(dot);
        }

        scroll->updateDots(0.f);
        scroll->updatePages();

        const int dynamicCount =
            static_cast<int>(scroll->m_dynamicObjects->count());
        const int pagesCount =
            static_cast<int>(scroll->m_pages->count());

        if (dynamicCount == 0 || pagesCount == 0) {
            return true;
        }

        if (pageID < 0 || pageID >= dynamicCount) {
            pageID = 0;
        }

        const int visualPage = pageID % pagesCount;

        auto* pageObject = scroll->m_pages->objectAtIndex(visualPage);
        auto* dynamicObject = scroll->m_dynamicObjects->objectAtIndex(pageID);

        if (!pageObject || !dynamicObject) {
            return true;
        }

        updatePageWithObject(pageObject, dynamicObject);
        scroll->repositionPagesLooped();

        log::info("Extreme Mode: custom IDs loaded successfully");
        return true;
    }
};
