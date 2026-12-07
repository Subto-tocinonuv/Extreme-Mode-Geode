
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(ExtremeMenuLayer, MenuLayer) {
    void onCreator(CCObject* sender) {
        (void)sender;

        log::info("Extreme Mode: Creator menu disabled");
    }
};
