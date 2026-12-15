#pragma once

#include <fc/plugin.hpp>

namespace fc_plugins::waitlate_grace {

// Declares forced waitlate and turn-rate grace for GOG dedicated servers.
fc::Patch definition(fc::Role role);

} // namespace fc_plugins::waitlate_grace
