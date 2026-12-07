#pragma once

namespace ExtremeStats {
    struct LevelStats {
        int bestPercent = 0;
        int attempts = 0;
        bool completed = false;
    };

    LevelStats get(int levelID);
    void addAttempt(int levelID);
    void updateBest(int levelID, int percent);
    void markCompleted(int levelID);
}
