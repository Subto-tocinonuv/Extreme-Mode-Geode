#include <Geode/Geode.hpp>
#include <Geode/modify/LevelTools.hpp>
#include <Geode/modify/LocalLevelManager.hpp>

#include "../data/LevelInfo.hpp"

#include <string>

using namespace geode::prelude;

class $modify(ExtremeLevelTools, LevelTools) {
public:
    $override
    static GJGameLevel* getLevel(int levelID, bool noString);

    $override
    static bool verifyLevelIntegrity(std::string levelString, int levelID);
};

GJGameLevel* ExtremeLevelTools::getLevel(int levelID, bool noString) {
    const auto* info = getExtremeLevelInfo(levelID);
    if (!info) {
        return LevelTools::getLevel(levelID, noString);
    }

    auto* level = GJGameLevel::create();
    if (!level) {
        log::error("Extreme Mode: failed to create level {}", levelID);
        return nullptr;
    }

    level->setLevelID(levelID);
    level->m_levelName = info->name;
    level->m_levelType = GJLevelType::Saved;
    level->m_difficulty = info->isDemon ? GJDifficulty::Demon : GJDifficulty::Insane;
    level->setStars(info->stars);
    level->setDemon(info->isDemon ? 1 : 0);

    // Geometry Dash's demon difficulty value 6 means Extreme Demon.
    // Polar Extremenes is a regular Insane level, not an Insane Demon.
    level->m_demonDifficulty = info->isDemon ? 6 : 0;
    level->m_requiredCoins = 0;

    if (!noString) {
        level->m_levelString = LocalLevelManager::sharedState()->getMainLevelString(levelID);
    }

    return level;
}

bool ExtremeLevelTools::verifyLevelIntegrity(std::string levelString, int levelID) {
    if (getExtremeLevelInfo(levelID)) {
        // These are bundled, local level strings, not uploaded online levels.
        return true;
    }

    return LevelTools::verifyLevelIntegrity(levelString, levelID);
}
