#pragma once

#include <fc/plugin.hpp>

namespace fc_plugins::speedpack_patch {

// Declares the dispenser strength correction before native launch-speed scaling.
fc::Patch definition(fc::Role role);

} // namespace fc_plugins::speedpack_patch
