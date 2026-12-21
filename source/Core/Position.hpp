// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_position
#define axiom_header_guard_core_position
#include <string>
#include <cstdint>
#include <cstdlib>
#include <charconv>

namespace Axiom::Core
{
    class [[nodiscard]] Position final
    {
        std::uint32_t m_line = 1u, m_column = 1u;
    public:
        constexpr compl Position() noexcept = default;

        explicit constexpr Position() noexcept = default;

        constexpr Position(const Position& other) noexcept = default;

        explicit consteval Position(Position&&) noexcept = delete;

        constexpr auto operator=(const Position&) noexcept -> Position& = default;

        consteval auto operator=(Position&&) noexcept -> Position& = delete;

        [[nodiscard]] consteval auto operator==(const Position&) const noexcept -> bool = delete;

        [[nodiscard]] consteval auto operator<=>(const Position&) const noexcept = delete;

        explicit constexpr Position(const std::uint32_t line, const std::uint32_t column) noexcept
        : m_line(line), m_column(column){}

        constexpr auto operator++() noexcept -> void
        {
            ++m_column;
        }

        constexpr auto operator++(int) noexcept -> void
        {
            ++m_line;
            m_column = 1u;
        }

        constexpr auto operator--() noexcept -> void
        {
            --m_column;
        }

        [[nodiscard]] constexpr auto operator+(const std::size_t size) const noexcept -> Position
        {
            return Position{m_line, static_cast<std::uint32_t>(m_column + size)};
        }

        [[nodiscard]] constexpr auto operator-(const Position rhs) const noexcept -> std::uint32_t
        {
            return (m_line not_eq rhs.m_line) or (m_column < rhs.m_column) ? 0u : m_column - rhs.
            m_column;
        }

        constexpr auto stringify(std::string& content) const noexcept -> void
        {
            char buffer[std::numeric_limits<std::uint32_t>::digits10 + 1];
            char* const end = buffer + sizeof(buffer);
            {
                const auto [ptr, ec] = std::to_chars(buffer, end, m_line);
                if(ec == std::errc{})
                    content.append(buffer, ptr);
                else
                    std::abort();
            }
            content.append(1uz, ':');
            const auto [ptr, ec] = std::to_chars(buffer, end, m_column);
            if(ec == std::errc{})
                content.append(buffer, ptr);
            else
                std::abort();
        }
    };
}

#endif