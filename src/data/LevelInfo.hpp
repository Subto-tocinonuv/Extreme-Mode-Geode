
#pragma once

struct ExtremeLevelInfo {
    int id;
    const char* name;
    int stars;
    bool isDemon;
};

inline constexpr ExtremeLevelInfo EXTREME_LEVELS[] = {
    {900001, "Stereo Extremeness", 10, true},
    {900002, "back on Extremeness", 10, true},
    {900003, "Polar Extremenes", 7, true},
    {900004, "Dry Extremenes", 10, true},
    {900005, "exrteme after extreme", 10, true},
};

inline constexpr int EXTREME_LEVEL_COUNT =
    static_cast<int>(sizeof(EXTREME_LEVELS) / sizeof(EXTREME_LEVELS[0]));

inline const ExtremeLevelInfo* getExtremeLevelInfo(int levelID) noexcept {
    for (const auto& level : EXTREME_LEVELS) {
        if (level.id == levelID) {
            return &level;
        }
    }

    return nullptr;
}
