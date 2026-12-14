#include "layout.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace fc_plugins::update_scheduling {
namespace {

constexpr std::string_view kGogImage = "BF2.GOG.59EDF52B";
constexpr std::string_view kSteamImage = "BF2.Steam.59EDE353";

// GOG NetPlayer records store nextObjState and the RTT mean/deviation at these offsets.
std::uint32_t kPlayerStates;
std::int32_t kPlayerStateStride = 0x208;
std::int32_t kPendingStateOffset = 0x4;
std::int32_t kRoundTripOffset = 0x1C4;

std::uint32_t kGameLoopUpdate;
std::uint32_t kSendToClients;
std::uint32_t kSentUpdate;
std::uint32_t kReceivedUpdateAck;
std::uint32_t kWriteObjects;

std::uint32_t kCurrentDestination;
std::uint32_t kHostTurn;
std::uint32_t kTurnRate;
std::uint32_t kNetworkTime;
std::uint32_t kAllocateObjectState;
std::uint32_t kFreeObjectState;
std::uint32_t kNetworkCreate;

} // namespace

std::optional<Layout> select_layout(std::string_view profile) {
    if (profile != kGogImage && profile != kSteamImage) {
        return std::nullopt;
    }

    if (profile == kGogImage) {
        kPlayerStates = 0x01ACEF50;
        kPlayerStateStride = 0x208;
        kPendingStateOffset = 0x4;
        kRoundTripOffset = 0x1C4;

        kGameLoopUpdate = 0x00133140;
        kSendToClients = 0x001C9C00;
        kSentUpdate = 0x001D2DB0;
        kReceivedUpdateAck = 0x001D2EB0;
        kWriteObjects = 0x001CD6A0;

        kCurrentDestination = 0x01BA9C2C;
        kHostTurn = 0x01BA9C4C;
        kTurnRate = 0x01A66048;
        kNetworkTime = 0x01BA5214;
        kAllocateObjectState = 0x001B5670;
        kFreeObjectState = 0x001B5720;
        kNetworkCreate = 0x001B33D0;
    }
    else {
        kPlayerStates = 0x01ACDAA0;
        kPlayerStateStride = 0x208;
        kPendingStateOffset = 0x4;
        kRoundTripOffset = 0x1C4;

        kGameLoopUpdate = 0x001323E0;
        kSendToClients = 0x001C8C80;
        kSentUpdate = 0x001D1E30;
        kReceivedUpdateAck = 0x001D1F30;
        kWriteObjects = 0x001CC720;

        kCurrentDestination = 0x01BA8778;
        kHostTurn = 0x01BA8798;
        kTurnRate = 0x01A64B54;
        kNetworkTime = 0x01BA3D60;
        kAllocateObjectState = 0x001B46C0;
        kFreeObjectState = 0x001B4770;
        kNetworkCreate = 0x001B2430;
    }

    Layout layout{
        .dedicated_render =
            {
                .rva = (kGameLoopUpdate + 0x7BA),
                .name = "dedicated renderer call",
                .evidence = fc::exact_bytes({0xE8}),
            },
        .client_visit_count =
            {
                .rva = (kSendToClients + 0x19),
                .name = "halve the send allowance per pass",
                .evidence = fc::exact_bytes({0x99, 0x2B, 0xC2, 0xD1, 0xF8}),
            },
        .acknowledgement_guard =
            {
                .rva = (kSentUpdate + 0x41),
                .name = "send timestamp for ACK storage",
                .evidence = fc::exact_bytes({0xE8}),
            },
        .acknowledgement_resume =
            {
                .rva = (kSentUpdate + 0x71),
                .name = "send interval calculation after ACK storage",
                // Resume at the absolute MOVSS load; its constant address is independent of the callback.
                .evidence = fc::exact_bytes({0xF3, 0x0F, 0x10, 0x05}),
            },
        .untracked_acknowledgement =
            {
                .rva = (kReceivedUpdateAck + 0x74),
                .name = "ACK without a native send slot",
                .evidence = fc::exact_bytes({0xE9, 0x39, 0x01, 0x00, 0x00}),
            },
        .round_trip_update =
            {
                .rva = (kReceivedUpdateAck + 0xAD),
                .name = "native RTT update from elapsed sample",
                // The estimator reads the player at EBP-4 and the elapsed seconds at EBP-1C.
                .evidence = fc::exact_bytes({0x8B, 0x45, 0xFC, 0xF3, 0x0F, 0x10, 0x45, 0xE4}),
            },
        .create_marker =
            {
                .rva = (kWriteObjects + 0xEE2),
                .name = "WriteObjects continuation after CREATE",
                .evidence = fc::exact_bytes({0xC7, 0x85, 0x7C, 0xFF, 0xFF, 0xFF, 0x06, 0x00, 0x00, 0x00}),
            },
        .send_window_result =
            {
                .rva = (kSendToClients + 0x151),
                .name = "native send window result",
                .evidence = fc::exact_bytes({0x0F, 0xB6, 0xD0, 0x85, 0xD2}),
            },
        .send_window =
            {
                .rva = (kSendToClients + 0x156),
                .name = "client send decision",
                .evidence = fc::exact_bytes({0x75, 0x05}),
            },
        .continue_destination_checks =
            {
                .rva = (kSendToClients + 0x15D),
                .name = "continue destination checks",
                .evidence = fc::exact_bytes({0xE8}),
            },
        .next_destination =
            {
                .rva = (kSendToClients + 0x98),
                .name = "continue client scan",
                .evidence = fc::exact_bytes({0x8B, 0x55, 0xF0, 0x83, 0xC2, 0x01, 0x89, 0x55, 0xF0}),
            },
        .next_update_turn =
            {
                .rva = (kSentUpdate + 0xDF),
                .name = "next client update turn",
                .evidence = fc::exact_bytes({0x03, 0x4D, 0xE8}),
            },
        .current_destination =
            {
                .rva = kCurrentDestination,
                .name = "curDst",
            },
        .host_turn =
            {
                .rva = kHostTurn,
                .name = "current host turn",
            },
        .turn_rate =
            {
                .rva = kTurnRate,
                .name = "simulation turns per second",
            },
        .network_time =
            {
                .rva = kNetworkTime,
                .name = "netTime",
            },
        .allocate_object_state =
            {
                .rva = kAllocateObjectState,
                .name = "NetObjStateMap::Alloc"
            },
        .free_object_state =
            {
                .rva = kFreeObjectState,
                .name = "NetObjStateMap::Free"
            },
        .received_update_ack =
            {   .rva = kReceivedUpdateAck,
                .name = "ReceivedUpdateAck"
            },
        .network_create =
            {
                .rva = kNetworkCreate,
                .name = "NetComm::Create",
                .evidence = fc::exact_bytes({0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8}),
            },
    };

    // Reserve only the pending-map pointer and RTT pair, leaving other NetPlayer fields to their owners.
    for (std::size_t player = 0; player < kMaximumPlayers; ++player) {
        const auto player_rva = (kPlayerStates + static_cast<std::int32_t>(player * kPlayerStateStride));
        layout.pending_states[player] = {
            .rva = (player_rva + kPendingStateOffset),
            .name = "pending object state map",
        };
        layout.round_trip_estimates[player] = {
            .rva = (player_rva + kRoundTripOffset),
            .name = "round-trip time estimate",
        };
    }

    return layout;
}

} // namespace fc_plugins::update_scheduling
