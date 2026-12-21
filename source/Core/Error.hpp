// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_error
#define axiom_header_guard_core_error
#include <cstddef>
#include <string_view>

namespace Axiom::Core
{
    class [[nodiscard]] Error final
    {
        std::size_t m_code;

        std::string_view m_message, m_data;
    public:
        constexpr compl Error() noexcept = default;

        explicit consteval Error() noexcept = delete;

        constexpr Error(const Error& other) noexcept = default;

        constexpr Error(Error&& other) noexcept = default;

        consteval auto operator=(const Error&) noexcept -> Error& = delete;

        consteval auto operator=(Error&&) noexcept -> Error& = delete;

        [[nodiscard]] consteval auto operator==(const Error&) const noexcept -> bool = delete;

        [[nodiscard]] consteval auto operator<=>(const Error&) const noexcept = delete;

        explicit constexpr Error(const std::size_t code) noexcept : m_code(code){}

        explicit constexpr Error(const std::size_t code, const std::string_view message) noexcept :
        m_code(code), m_message(message){}

        explicit constexpr Error(const std::size_t code, const std::string_view message, const std
        ::string_view data) noexcept : m_code(code), m_message(message), m_data(data){}

        auto report() noexcept -> void;
    };
}

#endif