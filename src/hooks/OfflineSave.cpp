
#include <Geode/Geode.hpp>

using namespace geode::prelude;

// Extreme Mode utiliza el almacenamiento propio de Geode.
// No modifica el archivo de guardado de Geometry Dash.
$on_mod(Loaded) {
    log::info("Extreme Mode: independent mod save enabled");
}
