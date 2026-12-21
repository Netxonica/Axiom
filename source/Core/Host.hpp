// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_host
#define axiom_header_guard_core_host
#include <optional>
#include "Core/System.hpp"
#include "Core/Architecture.hpp"

namespace Axiom::Core
{
    class [[nodiscard]] Host final
    {
        const Architecture m_architecture;

        const System m_system;
    public:
        constexpr compl Host() noexcept = default;

        explicit consteval Host() noexcept = delete;

        constexpr Host(const Host& other) noexcept = default;

        constexpr Host(Host&& other) noexcept = default;

        consteval auto operator=(const Host&) noexcept -> Host& = delete;

        consteval auto operator=(Host&&) noexcept -> Host& = delete;

        [[nodiscard]] consteval auto operator==(const Host&) const noexcept -> bool = delete;

        [[nodiscard]] consteval auto operator<=>(const Host&) const noexcept = delete;

        explicit constexpr Host(const Architecture architecture, const System system) noexcept :
        m_architecture(architecture), m_system(system){}

        [[nodiscard]] constexpr auto architecture() const noexcept -> Architecture
        {
            return m_architecture;
        }

        [[nodiscard]] constexpr auto system() const noexcept -> System
        {
            return m_system;
        }

        [[nodiscard]] static auto construct() noexcept -> std::optional<Host>;
    };
}

#endif