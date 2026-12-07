
#include <Geode/Geode.hpp>

#include "../data/LevelInfo.hpp"
#include "LevelStats.hpp"

#include <algorithm>
#include <string>

using namespace geode::prelude;

namespace ExtremeStats {
    namespace {
        bool isValidLevelID(int levelID) {
            return getExtremeLevelInfo(levelID) != nullptr;
        }

        std::string makeKey(int levelID, const char* field) {
            return std::string("level-") +
                std::to_string(levelID) + "-" + field;
        }
    }

    LevelStats get(int levelID) {
        if (!isValidLevelID(levelID)) {
            return {};
        }

        auto* mod = Mod::get();

        return {
            mod->getSavedValue<int>(makeKey(levelID, "best"), 0),
            mod->getSavedValue<int>(makeKey(levelID, "attempts"), 0),
            mod->getSavedValue<bool>(makeKey(levelID, "completed"), false),
        };
    }

    void addAttempt(int levelID) {
        if (!isValidLevelID(levelID)) {
            return;
        }

        const auto current = get(levelID);

        Mod::get()->setSavedValue<int>(
            makeKey(levelID, "attempts"),
            current.attempts + 1
        );
    }

    void updateBest(int levelID, int percent) {
        if (!isValidLevelID(levelID)) {
            return;
        }

        percent = std::clamp(percent, 0, 100);

        const auto current = get(levelID);

        if (percent > current.bestPercent) {
            Mod::get()->setSavedValue<int>(
                makeKey(levelID, "best"),
                percent
            );
        }
    }

    void markCompleted(int levelID) {
        if (!isValidLevelID(levelID)) {
            return;
        }

        updateBest(levelID, 100);

        Mod::get()->setSavedValue<bool>(
            makeKey(levelID, "completed"),
            true
        );
    }
}
