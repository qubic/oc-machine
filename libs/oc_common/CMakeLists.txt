# Shared library: OC wire-message definitions + runtime config + minimal HTTP client.
#
# NOTE: signature verification (FourQ/SchnorrQ) is intentionally NOT compiled here. Mirroring
# the OM machine, the OC machine trusts the bundle: a Core node only sends an OcMachineInvocation
# after its engine has confirmed QUORUM (451) valid signatures. Re-verification is
# an optional feature for interfaces that forward the bundle to an external verifier; if added
# later it needs a GCC/Clang shim for Qubic Core's MSVC-only four_q.h (see git history / project notes).

set(QUBIC_CORE_DIR ${CMAKE_SOURCE_DIR}/submodules/qubic_core)
if(NOT EXISTS ${QUBIC_CORE_DIR}/src/oc_core/core_oc_network_messages.h)
    message(FATAL_ERROR
        "qubic_core submodule missing. Run: git submodule update --init --depth 1")
endif()

add_library(oc_common STATIC
    src/config.cpp
    src/http_client.cpp)

# Both roots are needed: network_messages/ resolves from src/, lib/platform_common/ from the top.
target_include_directories(oc_common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${QUBIC_CORE_DIR}/src
    ${QUBIC_CORE_DIR})

target_compile_features(oc_common PUBLIC cxx_std_20)

# OpenSSL backs the https option of httpPost (OC_MACHINE_MOCK_SERVICE_URL=https://...).
find_package(OpenSSL REQUIRED)
target_link_libraries(oc_common PRIVATE OpenSSL::SSL OpenSSL::Crypto)
