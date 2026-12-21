// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_lexer
#define axiom_header_guard_core_lexer
#include <vector>
#include <type_traits>
#include <string_view>
#include "Core/Position.hpp"

namespace Axiom::Core
{
    using Strings = std::vector<std::string>;

    template<class, class> class [[nodiscard]] Lexer;

    template<class T> requires std::is_enum_v<T> class [[nodiscard]] Token final
    {
        const T m_type;

        const std::uint32_t m_extended = 0u;

        const Position m_start;
    public:
        constexpr compl Token() noexcept = default;

        explicit consteval Token() noexcept = delete;

        constexpr Token(const Token& other) noexcept = default;

        constexpr Token(Token&& other) noexcept = default;

        consteval auto operator=(const Token&) noexcept -> Token& = delete;

        consteval auto operator=(Token&&) noexcept -> Token& = delete;

        [[nodiscard]] consteval auto operator==(const Token&) const noexcept -> bool = delete;

        [[nodiscard]] consteval auto operator<=>(const Token&) const noexcept = delete;
        
        explicit constexpr Token(const T token, const Position position) noexcept : m_type(token),
        m_start(position){}

        template<class Error> explicit constexpr Token(const T token, const Position position,
        const std::string_view content, Lexer<T, Error>& lexer) noexcept : m_type(token),
        m_extended(static_cast<std::uint32_t>(lexer.named_tokens().size())), m_start(position)
        {
            lexer.named_tokens().emplace_back(content);
        }

        [[nodiscard]] constexpr auto type() const noexcept -> T
        {
            return m_type;
        }

        [[nodiscard]] constexpr auto start() const noexcept -> Position
        {
            return m_start;
        }

        [[nodiscard]] constexpr auto named(const std::vector<std::string_view>& named_tokens) const
        noexcept -> std::string_view
        {
            return named_tokens[m_extended];
        }
    };

    template<class T, class Error> class [[nodiscard]] Lexer final
    {
        std::vector<Token<T>> m_tokens;

        std::vector<std::string_view> m_named_tokens;

        std::vector<std::string> m_strings;

        std::vector<Error> m_errors;
    public:
        constexpr compl Lexer() noexcept = default;

        explicit constexpr Lexer() noexcept = default;

        explicit consteval Lexer(const Lexer& other) noexcept = delete;

        constexpr Lexer(Lexer&& other) noexcept : m_tokens(std::move(other.m_tokens)),
        m_named_tokens(std::move(other.m_named_tokens)), m_strings(std::move(other.m_strings)){}

        consteval auto operator=(const Lexer&) noexcept -> Lexer& = delete;

        consteval auto operator=(Lexer&&) noexcept -> Lexer& = delete;

        [[nodiscard]] consteval auto operator==(const Lexer&) const noexcept -> bool = delete;

        [[nodiscard]] consteval auto operator<=>(const Lexer&) const noexcept = delete;

        [[nodiscard]] constexpr auto ok() const noexcept -> bool
        {
            return m_errors.empty();
        }

        [[nodiscard]] constexpr auto errors() noexcept -> std::vector<Error>&
        {
            return m_errors;
        }

        [[nodiscard]] constexpr auto errors() const noexcept -> const std::vector<Error>&
        {
            return m_errors;
        }

        [[nodiscard]] constexpr auto tokens() noexcept -> std::vector<Token<T>>&
        {
            return m_tokens;
        }

        [[nodiscard]] constexpr auto tokens() const noexcept -> const std::vector<Token<T>>&
        {
            return m_tokens;
        }

        [[nodiscard]] constexpr auto named_tokens() noexcept -> std::vector<std::string_view>&
        {
            return m_named_tokens;
        }

        [[nodiscard]] constexpr auto named_tokens() const noexcept -> const std::vector<std::
        string_view>&
        {
            return m_named_tokens;
        }

        constexpr auto perhaps_spatial_optimization() noexcept -> void
        {
            if(m_errors.empty())
            {
                m_tokens.shrink_to_fit();
                m_named_tokens.shrink_to_fit();
                m_strings.shrink_to_fit();
            }
            else
                m_errors.shrink_to_fit();
        }
    };
}

#endif