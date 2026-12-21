// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_system
#define axiom_header_guard_core_system
#include <cstdint>
#include <utility>
#include <string_view>

namespace Axiom::Core
{
    enum class [[nodiscard]] System : std::uint8_t
    {
        Darwin = 0u,
        Linux = 1u,
        Windows = 2u
    };

    [[nodiscard]] constexpr auto Stringify(const System system) noexcept -> std::string_view
    {
        switch(system)
        {
            using enum System;
            case Darwin:
                return "darwin";
            case Linux:
                return "linux";
            case Windows:
                return "windows";
        }
        std::unreachable();
    }
}

#endif