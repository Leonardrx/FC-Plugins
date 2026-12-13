#include "patch.hpp"

#include "handler.hpp"

namespace fc_plugins::update_scheduling {

fc::Patch definition() {
    return fc::Patch{.id = "UpdateScheduling",
                     .description = "Send game updates to every client every turn instead of staggering them.",
                     .category = "Networking",
                     .enabled = true,
                     .variants = {fc::variant<Handler>({"BF2.GOG.59EDF52B", "BF2.Steam.59EDE353"}, fc::Role::All)}};
}

} // namespace fc_plugins::update_scheduling
