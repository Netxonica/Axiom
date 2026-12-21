// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_forge_forken
#define axiom_header_guard_forge_forken
#include <cstdint>

namespace Axiom::Forge
{
    enum class [[nodiscard]] Forken : std::uint8_t
    {
        Unknown = 0u,
        Unit = 1u,
        Identifier = 2u,
        StartNode = 3u,
        EndNode = 4u
    };
}

#endif