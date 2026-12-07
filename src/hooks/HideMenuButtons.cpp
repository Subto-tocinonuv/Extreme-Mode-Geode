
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

        // Guardar las recompensas originales.
        int originalStars = level->m_stars;
        int originalCoins = level->m_coins;

        // Bloquear estrellas y monedas durante el cálculo.
        level->setStars(0);
        level->m_coins = 0;

        GameLevelManager::updateLevelRewards(level);

        // Restaurar los datos del nivel.
        level->setStars(originalStars);
        level->m_coins = originalCoins;

        log::info("Extreme Mode: global rewards blocked for {}", level->m_levelID);
    }
};
