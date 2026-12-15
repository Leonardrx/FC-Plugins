#pragma once

#include <fc/plugin.hpp>

namespace fc_plugins::update_scheduling {

// Defines host update scheduling and CREATE response handling for the supported GOG dedicated build.
fc::Patch definition(fc::Role role);

} // namespace fc_plugins::update_scheduling
