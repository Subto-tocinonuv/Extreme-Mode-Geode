
#include <Geode/Geode.hpp>
#include <Geode/modify/GameLevelManager.hpp>

#include "../data/LevelInfo.hpp"

using namespace geode::prelude;

class $modify(ExtremeGameLevelManager, GameLevelManager) {
    void updateLevelRewards(GJGameLevel* level) {
        if (!level || !getExtremeLevelInfo(level->m_levelID)) {
            GameLevelManager::updateLevelRewards(level);
            return;
        }

        int originalStars = level->m_stars;
        level->setStars(0);

        GameLevelManager::updateLevelRewards(level);

        level->setStars(originalStars);
    }
};
