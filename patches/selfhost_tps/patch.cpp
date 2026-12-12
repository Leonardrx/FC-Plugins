#include "patch.hpp"

#include <fc/native.hpp>
#include <cstdint>

namespace fc_plugins::selfhost_tps {
namespace {
    
// Raises the hardcoded selfhost turn rate from 20 to 30 TPS

class Handler {
  public:
    void plan(fc::Plan &plan) {
        const bool steam = plan.profile() == "BF2.Steam.59EDE353";

        const std::uint32_t net_fps = steam ? 0x3e8e94u : 0x3e9e94u;
        const std::uint32_t write_shell_update = steam ? 0x1e662fu : 0x1e76cfu;
        const std::uint32_t host_game = steam ? 0x1dc1a1u : 0x1dd251u;

        const fc::DataLocation<std::uint32_t> net_fps_limit{net_fps, "Selfhost NetFps", fc::expect(std::uint32_t{20})};
        plan.write(net_fps_limit, std::uint32_t{30});

        const fc::CodeLocation shell_update_jz{write_shell_update, "WriteShellUpdate JZ", fc::exact_bytes({0x74, 0x0d})};
        plan.write(shell_update_jz, fc::byte_array<0xeb, 0x0d>());

        const fc::CodeLocation host_game_jz{host_game, "CNetHostGame JZ", fc::exact_bytes({0x74, 0x1b})};
        plan.write(host_game_jz, fc::byte_array<0xeb, 0x1b>());
    }
};

} // namespace

fc::Patch definition() {
    return fc::Patch{.id = "SelfhostTps",
                    .description = "Sets your Server TPS to 30 instead of 20 when Selfhosting a game.",
                    .category = "Server",
                    .enabled = true,
                    .variants = {fc::variant<Handler>({"BF2.Steam.59EDE353", "BF2.GOG.59EDF52B"}, fc::Role::Client)}};
}

} // namespace fc_plugins::selfhost_tps

