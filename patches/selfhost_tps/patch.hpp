#pragma once

#include <fc/plugin.hpp>

namespace fc_plugins::selfhost_tps {

// Makes Selfhosts run at 30 Tps instead of 20
fc::Patch definition();

} // namespace fc_plugins::selfhost_tps
