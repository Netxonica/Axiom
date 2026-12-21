// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_formula
#define axiom_header_guard_core_formula
#include <optional>
#include <filesystem>

namespace Axiom::Core
{
    class [[nodiscard]] Formula final
    {
        const std::filesystem::path m_cache, m_output, m_source, m_forge;
    public:
        constexpr compl Formula() noexcept = default;

        explicit consteval Formula() noexcept = delete;

        explicit consteval Formula(const Formula&) noexcept = delete;

        constexpr Formula(Formula&& other) noexcept = default;

        consteval auto operator=(const Formula&) noexcept -> Formula& = delete;

        consteval auto operator=(Formula&&) noexcept -> Formula& = delete;

        [[nodiscard]] consteval auto operator==(const Formula&) const noexcept -> bool = delete;

        [[nodiscard]] consteval auto operator<=>(const Formula&) const noexcept = delete;

        explicit constexpr Formula(std::filesystem::path&& cache, std::filesystem::path&& output,
        std::filesystem::path&& source, std::filesystem::path&& forge) noexcept : m_cache(std::
        forward<std::filesystem::path>(cache)), m_output(std::forward<std::filesystem::path>(output
        )), m_source(std::forward<std::filesystem::path>(source)), m_forge(std::forward<std::
        filesystem::path>(forge)){}

        [[nodiscard]] static auto construct(const std::string_view name) noexcept -> std::optional<
        Formula>;

        [[nodiscard]] constexpr auto forge() const noexcept -> const std::filesystem::path&
        {
            return m_forge;
        }

        [[nodiscard]] constexpr auto forge_lexical(const std::string_view name) const noexcept ->
        std::filesystem::path
        {
            std::filesystem::path value = m_cache / name;
            value += ".forging";
            return value;
        }
    };
}

#endif