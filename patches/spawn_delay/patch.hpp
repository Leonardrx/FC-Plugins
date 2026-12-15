#pragma once

#include <fc/plugin.hpp>

namespace fc_plugins::spawn_delay {

// Declares the server's configurable network team wave interval in SetSpawnDelay.
fc::Patch definition(fc::Role role);

} // namespace fc_plugins::spawn_delay
