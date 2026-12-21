// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_forge_error
#define axiom_header_guard_forge_error
#include <format>
#include <filesystem>
#include <string_view>
#include "Core/Style.hpp"
#include "Core/Position.hpp"
#include "Core/Character.hpp"

namespace Axiom::Forge
{
    class [[nodiscard]] LexerError final
    {
        const std::uint8_t m_code;

        const char m_character = 0;

        const Core::Position m_start, m_position;

        const std::string_view m_identifier;
    public:
        constexpr compl LexerError() noexcept = default;

        explicit consteval LexerError() noexcept = delete;

        constexpr LexerError(const LexerError& other) noexcept = default;

        constexpr LexerError(LexerError&& other) noexcept = default;

        consteval auto operator=(const LexerError&) noexcept -> LexerError& = delete;

        consteval auto operator=(LexerError&&) noexcept -> LexerError& = delete;

        [[nodiscard]] consteval auto operator==(const LexerError&) const noexcept -> bool = delete;

        [[nodiscard]] consteval auto operator<=>(const LexerError&) const noexcept = delete;

        explicit constexpr LexerError(const std::uint8_t code) noexcept : m_code(code){}

        explicit constexpr LexerError(const std::uint8_t code, const Core::Position start) noexcept
        : m_code(code), m_start(start){}

        explicit constexpr LexerError(const std::uint8_t code, const char character, const Core::
        Position position) noexcept : m_code(code), m_character(character), m_position(position){}

        explicit constexpr LexerError(const std::uint8_t code, const Core::Position start, const
        Core::Position position, const std::string_view identifier) noexcept : m_code(code),
        m_start(start), m_position(position), m_identifier(identifier){}

        [[nodiscard]] constexpr auto code() const noexcept -> std::uint8_t
        {
            return m_code;
        }

        constexpr auto report(const std::filesystem::path& path, std::string& content) const
        noexcept -> void
        {
            content.append(2uz, '\n');
            content += Core::Style::Problem;
            content += "error";
            content += Core::Style::Token;
            content += "[FRG";
            content += std::format("{:02}", m_code);
            content.append(1uz, ']');
            content += Core::Style::Problem;
            content += " at ";
            content += Core::Style::Path;
            content += path.string();
            switch(m_code)
            {
                case 0u:
                case 1u:
                case 2u:
                    content.append(1uz, ':');
                    m_position.stringify(content);
                break;
                default:
                break;
            }
            content += Core::Style::Normal;
            content += ":\n\t";
            switch(m_code)
            {
                case 0u:
                    content += "the token ";
                    content += Core::Style::Data;
                    content += m_identifier;
                    content += Core::Style::Normal;
                    content += " starting at ";
                    content += Core::Style::Path;
                    content += path.string();
                    content.append(1uz, ':');
                    m_start.stringify(content);
                    content += Core::Style::Normal;
                    content += " is not recognized";
                break;
                case 1u:
                    content += "the character ";
                    content += Core::Style::Data;
                    visualize(m_character, content);
                    content += Core::Style::Normal;
                    content += " is not recognized";
                break;
                case 2u:
                    content += "expected ";
                    content += Core::Style::Data;
                    content.append(1uz, '/');
                    content += Core::Style::Normal;
                    content += " for a single-line comment, or ";
                    content += Core::Style::Data;
                    content.append(1uz, '*');
                    content += Core::Style::Normal;
                    content += " for a multi-line comment, found the character ";
                    content += Core::Style::Data;
                    visualize(m_character, content);
                    content += Core::Style::Normal;
                    content += " instead";
                break;
                case 3u:
                    content += "expected ";
                    content += Core::Style::Data;
                    content.append(1uz, '/');
                    content += Core::Style::Normal;
                    content += " for a single-line comment, or ";
                    content += Core::Style::Data;
                    content += "**/";
                    content += Core::Style::Normal;
                    content += " for a multi-line comment, before the end of the file";
                break;
                case 4u:
                    content += "expected ";
                    content += Core::Style::Data;
                    content += "*/";
                    content += Core::Style::Normal;
                    content += " to end the multi-line comment starting at ";
                    content += Core::Style::Path;
                    content += path.string();
                    content.append(1uz, ':');
                    m_start.stringify(content);
                    content += Core::Style::Normal;
                    content += " before the end of the file";
                break;
                case 5u:
                    content += "expected ";
                    content += Core::Style::Data;
                    content.append(1uz, '/');
                    content += Core::Style::Normal;
                    content += " to end the multi-line comment starting at ";
                    content += Core::Style::Path;
                    content += path.string();
                    content.append(1uz, ':');
                    m_start.stringify(content);
                    content += Core::Style::Normal;
                    content += " before the end of the file";
            }
        }
    };
}

#endif