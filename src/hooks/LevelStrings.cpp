
#include <Geode/Geode.hpp>
#include <Geode/modify/LocalLevelManager.hpp>

#include "../data/LevelInfo.hpp"

#include <string>

using namespace geode::prelude;

class $modify(ExtremeLocalLevelManager, LocalLevelManager) {
    std::string getMainLevelString(int levelID) {
        int resourceID = 0;

        for (int i = 0; i < EXTREME_LEVEL_COUNT; ++i) {
            if (EXTREME_LEVELS[i].id == levelID) {
                resourceID = i + 1;
                break;
            }
        }

        if (resourceID == 0) {
            return LocalLevelManager::getMainLevelString(levelID);
        }

        auto file = CCString::createWithFormat(
            "level%i.txt"_spr,
            resourceID
        );

        if (!file) {
            log::error("Extreme Mode: could not resolve level {}", resourceID);
            return {};
        }

        auto content = CCString::createWithContentsOfFile(
            file->getCString()
        );

        if (!content) {
            log::error("Extreme Mode: could not read level{}.txt", resourceID);
            return {};
        }

        return std::string(content->getCString());
    }
};
