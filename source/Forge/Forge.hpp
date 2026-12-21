// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_forge
#define axiom_header_guard_forge
#include <expected>
#include <filesystem>
#include "Core/Sets.hpp"
#include "Core/Token.hpp"
#include "Forge/Unit.hpp"
#include "Forge/Error.hpp"
#include "Forge/Forken.hpp"
#include "Core/Identifier.hpp"

namespace Axiom::Forge
{
    inline constexpr auto Tokenize = [](const char*& offset, const Core::Position position, const
    Core::Position start, Core::Lexer<Forken, LexerError>& lexer) noexcept -> void
    {
        const std::uint32_t counter = position - start;
        if(counter > 0uz)
        {
            const std::string_view content{offset, counter};
            offset = nullptr;
            const Forken token = content == "unit" ? Forken::Unit : Core::Identifier(content) ?
            Forken::Identifier : Forken::Unknown;
            switch(token)
            {
                default:
                    lexer.tokens().emplace_back(Core::Token<Forken>{token, start});
                break;
                case Forken::Unknown:
                    lexer.tokens().emplace_back(Core::Token<Forken>{Forken::Unknown, start, content
                    , lexer});
                    lexer.errors().emplace_back(LexerError{0u, start, position, content});
                break;
                case Forken::Identifier:
                    lexer.tokens().emplace_back(Core::Token<Forken>{Forken::Identifier, start,
                    content, lexer});
            }
        }
    };

    inline constexpr auto TokenizePunctuation = [](const Forken token, const Core::Position start,
    Core::Lexer<Forken, LexerError>& lexer)
    {
        lexer.tokens().emplace_back(Core::Token<Forken>{token, start});
    };

    [[nodiscard]] constexpr auto LexicalTransformation(const std::string_view content) noexcept ->
    Core::Lexer<Forken, LexerError>
    {
        Core::Lexer<Forken, LexerError> lexer;
        Core::Position position, start, mlcp;
        const char* offset = nullptr;
        enum class [[nodiscard]] Context : std::uint8_t
        {
            General = 0u,
            PreComment = 1u,
            SingleLineComment = 2u,
            MultiLineComment = 3u,
            MultiLineEndComment = 4u
        };
        Context context = Context::General;
        for(const char& character : content)
        {
            switch(context)
            {
                using enum Context;
                case General:
                    switch(character)
                    {
                        case '_':
                        case $axiom_alphanumeric:
                            if(offset == nullptr)
                            {
                                start = position;
                                offset = std::addressof(character);
                            }
                        break;
                        case $axiom_whitespace:
                            Tokenize(offset, position, start, lexer);
                        break;
                        case '{':
                            Tokenize(offset, position, start, lexer);
                            TokenizePunctuation(Forken::StartNode, position, lexer);
                        break;
                        case '}':
                            Tokenize(offset, position, start, lexer);
                            TokenizePunctuation(Forken::EndNode, position, lexer);
                        break;
                        case '/':
                            context = PreComment;
                            Tokenize(offset, position, start, lexer);
                        break;
                        default:
                            lexer.errors().emplace_back(LexerError{1u, character, position});
                    }
                break;
                case PreComment:
                    switch(character)
                    {
                        case '/':
                            context = SingleLineComment;
                        break;
                        case '*':
                            mlcp = position;
                            --mlcp;
                            context = MultiLineComment;
                        break;
                        case '\n':
                            if(std::addressof(content.back()) not_eq std::addressof(character))
                            {
                                context = General;
                                lexer.errors().emplace_back(LexerError{2u, character, position});
                            }
                            else
                                lexer.errors().emplace_back(LexerError{3u});
                        break;
                        default:
                            context = General;
                            lexer.errors().emplace_back(LexerError{2u, character, position});
                    }
                break;
                case SingleLineComment:
                    if(character == '\n')
                        context = General;
                break;
                case MultiLineComment:
                    if(character == '*')
                        context = MultiLineEndComment;
                break;
                case MultiLineEndComment:
                    switch(character)
                    {
                        default:
                            context = MultiLineComment;
                        break;
                        case '\n':
                            if(std::addressof(content.back()) not_eq std::addressof(character))
                                context = MultiLineComment;
                        break;
                        case '/':
                            context = General;
                        break;
                        case '*':
                        break;
                    }
            }
            character == '\n' ? position++ : ++position;
        }
        switch(context)
        {
            using enum Context;
            default:
            break;
            case MultiLineComment:
                lexer.errors().emplace_back(LexerError{4uz, mlcp});
            break;
            case MultiLineEndComment:
                lexer.errors().emplace_back(LexerError{5uz, mlcp});
        }
        lexer.perhaps_spatial_optimization();
        return lexer;
    }

    [[nodiscard]] auto LexicalRepresentation(const std::filesystem::path& forge, const std::
    filesystem::path& path, const Core::Lexer<Forken, LexerError>& lexer) noexcept -> bool;

    [[nodiscard]] constexpr auto ParsingTransformation(const Core::Lexer<Forken, LexerError>&)
    noexcept -> std::expected<Units, int>
    {
        return Units{};
    }
}

#endif