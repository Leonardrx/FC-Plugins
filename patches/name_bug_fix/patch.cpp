#include "patch.hpp"

#include <fc/native.hpp>

#include <cstdint>
#include <format>
#include <optional>
#include <string_view>

namespace fc_plugins::name_bug_fix {
namespace {

// Disconnect receives a native player index in ECX; SetNotPlaying receives it on the caller-cleaned stack.
using Disconnect = fc::NativeCall<void(std::int32_t player) noexcept, fc::abi::Ecx>;
using SetNotPlaying = void(__cdecl *)(std::int32_t player) noexcept;

// Pairs native membership cleanup with warmup and post-load disconnect calls.
struct Layout {
    fc::FunctionLocation<SetNotPlaying> set_not_playing;
    fc::CallLocation<Disconnect> warmup_departure;
    fc::CallLocation<Disconnect> post_load_timeout;
};

// Returns the native layout for an exact image profile, or nullopt if unsupported.
std::optional<Layout> select_layout(std::string_view profile) {
    if (profile != "BF2.GOG.59EDF52B" && profile != "BF2.Steam.59EDE353") {
        return std::nullopt;
    }

    std::uint32_t set_not_playing_rva;
    std::uint32_t warmup_departure_rva;
    std::uint32_t post_load_timeout_rva;
    std::uint32_t netcomm_disconnect_rva;

    if (profile == "BF2.GOG.59EDF52B") {
        set_not_playing_rva = 0x001B9440;
        warmup_departure_rva = 0x001DDFDF;
        post_load_timeout_rva = 0x001E42E4;
        netcomm_disconnect_rva = 0x001B3A90;
    }
    else {
        set_not_playing_rva = 0x001B8490;
        warmup_departure_rva = 0x001DCF2F;
        post_load_timeout_rva = 0x001E3234;
        netcomm_disconnect_rva = 0x001B2AF0;
    }

    return Layout{
        .set_not_playing = {.rva = set_not_playing_rva},
        .warmup_departure = {.rva = warmup_departure_rva,
                             .name = "warmup dropped player",
                             .evidence = fc::direct_call_to(
                                 fc::Location{.image = std::string{profile}, .rva = netcomm_disconnect_rva, .name = "NetComm::Disconnect"})},
        .post_load_timeout = {.rva = post_load_timeout_rva,
                              .name = "post-load player timeout",
                              .evidence = fc::direct_call_to(
                                  fc::Location{.image = std::string{profile}, .rva = netcomm_disconnect_rva, .name = "NetComm::Disconnect"})},
    };
}

class Handler {
  public:
    // Replaces the warmup departure and post-load timeout calls with native membership cleanup.
    void plan(fc::Plan &plan) {
        const auto layout = select_layout(plan.profile());
        if (!layout) {
            plan.fail(std::format("No native layout for image profile '{}'", plan.profile()));
            return;
        }

        set_not_playing_ = plan.function(layout->set_not_playing);

        // These callers already clear shell names. SetNotPlaying clears pending playing membership,
        // calls Disconnect once, then clears the mapped guest's pending membership.
        const auto cleanup = [this](std::int32_t player) noexcept {
            static_cast<void>(set_not_playing_.call(player));
        };

        plan.hook_call(layout->warmup_departure, cleanup);

        plan.hook_call(layout->post_load_timeout, cleanup);
    }

  private:
    fc::NativeFunction<SetNotPlaying> set_not_playing_;
};

} // namespace

fc::Patch definition(fc::Role role) {
    fc::Patch patch{
        .id = "NameBugFix",
        .description = "Fixes the bug where players that leave during warmup are not properly cleaned up and another player can inherit their name.",
        .enabled = true,
        .variants = {fc::variant<Handler>({"BF2.GOG.59EDF52B", "BF2.Steam.59EDE353"}, fc::Role::All)}};

    if (role == fc::Role::Client) {
        patch.category = "Selfhost";
    }
    else {
        patch.category = "Server";
    }

    return patch;
}

} // namespace fc_plugins::name_bug_fix
