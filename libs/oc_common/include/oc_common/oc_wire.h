// OC wire-message definitions — the format an OC machine receives from a Qubic Core node
// over the private out-of-band channel.
//
// The structs come from the qubic_core submodule so the wire format is defined in exactly one
// place. NETWORK_MESSAGES_WITHOUT_CORE_DEPENDENCIES is an upstream escape hatch that makes
// network_messages/ usable without the rest of the node.

#pragma once

#ifndef NETWORK_MESSAGES_WITHOUT_CORE_DEPENDENCIES
#define NETWORK_MESSAGES_WITHOUT_CORE_DEPENDENCIES
#endif
#include "network_messages/common_def.h"
#include "network_messages/header.h"
#include "oc_core/core_oc_network_messages.h"

#include <cstdint>

namespace oc_common
{

using ::OcMachineInvocation;
using ::RequestResponseHeader;
using ::SignerEntry;

inline constexpr std::uint8_t OC_MACHINE_INVOCATION_TYPE = OcMachineInvocation::type();

// QUORUM, SIGNATURE_SIZE and NUMBER_OF_COMPUTORS come from common_def.h as macros and are
// used unqualified.

// Vendored: upstream defines this in oc_core/oc_engine.h, which pulls in the whole node.
inline constexpr std::uint32_t MAX_OC_REQUEST_SIZE = MAX_INPUT_SIZE - 16;

// Maximum bytes of an OcMachineInvocation message body (excludes the 8-byte framing header).
inline constexpr std::uint32_t MAX_OC_MACHINE_INVOCATION_BODY_SIZE =
    sizeof(OcMachineInvocation) + MAX_OC_REQUEST_SIZE + QUORUM * sizeof(SignerEntry);

static_assert(MAX_OC_MACHINE_INVOCATION_BODY_SIZE == 16 + 1008 + 451 * 66,
              "Unexpected maximum OcMachineInvocation body size (≈ 30,790 bytes).");

} // namespace oc_common
