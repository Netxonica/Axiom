// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_architecture
#define axiom_header_guard_core_architecture
#include <cstdint>
#include <utility>
#include <string_view>

namespace Axiom::Core
{
    enum class [[nodiscard]] Architecture : std::uint8_t
    {
        Arm64 = 0u,
        Amd64 = 1u
    };

    [[nodiscard]] constexpr auto Stringify(const Architecture architecture) noexcept -> std::
    string_view
    {
        switch(architecture)
        {
            using enum Architecture;
            case Arm64:
                return "arm64";
            case Amd64:
                return "amd64";
        }
        std::unreachable();
    }
}

#endif