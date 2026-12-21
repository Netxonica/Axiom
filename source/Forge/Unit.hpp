// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_forge_unit
#define axiom_header_guard_forge_unit
#include <vector>
#include "Core/System.hpp"
#include "Core/Architecture.hpp"

namespace Axiom::Forge
{
    class [[nodiscard]] Unit final
    {
        Core::System m_system;

        Core::Architecture m_architecture;
    public:
        constexpr compl Unit() noexcept = default;

        [[nodiscard]] constexpr auto system() const noexcept -> Core::System
        {
            return m_system;
        }

        [[nodiscard]] constexpr auto architecture() const noexcept -> Core::Architecture
        {
            return m_architecture;
        }
    };

    using Units = std::vector<Unit>;
}

#endif