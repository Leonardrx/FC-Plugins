#pragma once

#include <fc/plugin.hpp>

namespace fc_plugins::object_budget {

// Declares larger ordinary object-state and ordnance-event thresholds for GOG dedicated servers.
fc::Patch definition(fc::Role role);

} // namespace fc_plugins::object_budget
