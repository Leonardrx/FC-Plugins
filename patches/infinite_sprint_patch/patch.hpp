#pragma once

#include <fc/plugin.hpp>

namespace fc_plugins::infinite_sprint_patch {

// Declares recovery from an overheated roll failure during infantry sprinting.
fc::Patch definition(fc::Role role);

} // namespace fc_plugins::infinite_sprint_patch
