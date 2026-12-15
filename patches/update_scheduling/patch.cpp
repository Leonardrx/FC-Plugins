#include "patch.hpp"

#include "handler.hpp"

namespace fc_plugins::update_scheduling {

fc::Patch definition(fc::Role role) {
    fc::Patch patch{
                .id = "UpdateScheduling",
                .description = "Send game updates to every client every turn instead of staggering them.",
                .enabled = true,
                .variants = {fc::variant<Handler>({"BF2.GOG.59EDF52B", "BF2.Steam.59EDE353"}, fc::Role::All)}};

    if (role == fc::Role::Client) {
        patch.category = "Selfhost";
    }
    else {
        patch.category = "Networking";
    }

    return patch;
}

} // namespace fc_plugins::update_scheduling
