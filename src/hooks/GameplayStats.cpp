
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include "../data/LevelInfo.hpp"
#include "../stats/LevelStats.hpp"

using namespace geode::prelude;

class $modify(ExtremePlayLayer, PlayLayer) {
    bool shouldTrackExtremeLevel() const {
        if (!m_level || m_isPracticeMode || m_isTestMode || m_useReplay) {
            return false;
        }

        const int levelID = static_cast<int>(m_level->m_levelID);

        return getExtremeLevelInfo(levelID) != nullptr;
    }

    int extremeLevelID() const {
        return static_cast<int>(m_level->m_levelID);
    }

    void resetLevel() {
        if (shouldTrackExtremeLevel()) {
            ExtremeStats::addAttempt(extremeLevelID());
        }

        PlayLayer::resetLevel();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (shouldTrackExtremeLevel()) {
            ExtremeStats::updateBest(
                extremeLevelID(),
                getCurrentPercentInt()
            );
        }

        PlayLayer::destroyPlayer(player, object);
    }

    void levelComplete() {
        if (shouldTrackExtremeLevel()) {
            ExtremeStats::markCompleted(extremeLevelID());
        }

        PlayLayer::levelComplete();
    }

    void onExit() {
        if (shouldTrackExtremeLevel()) {
            ExtremeStats::updateBest(
                extremeLevelID(),
                getCurrentPercentInt()
            );
        }

        PlayLayer::onExit();
    }
};
