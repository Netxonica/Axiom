// Copyright 2026 Netxonica. All Rights Reserved.
#include "Forge/Forge.hpp"
#include <format>
#include "Core/File.hpp"

namespace Axiom::Forge
{
    [[nodiscard]] auto LexicalRepresentation(const std::filesystem::path& forge, const std::
    filesystem::path& path, const Core::Lexer<Forken, LexerError>& lexer) noexcept -> bool
    {
        std::string tabs = "\n\t", content = "lexical analysis of ";
        content += forge;
        content += "...\n\nerrors\n{";
        for(const LexerError& error : lexer.errors())
        {
            content += tabs;
            content += "error FRG";
            content += std::format("{:02}", error.code());
        }
        content += "\n}\n\ntokens\n{";
        for(const Core::Token<Forken> token : lexer.tokens())
            switch(token.type())
            {
                case Forken::Unknown:
                    content += tabs;
                    content += "unknown token ";
                    {
                        const std::string_view named = token.named(lexer.named_tokens());
                        content += named;
                        content += " @ [";
                        token.start().stringify(content);
                        content += "];[";
                        (token.start() + named.size()).stringify(content);
                        content.append(1uz, ']');
                    }
                break;
                case Forken::StartNode:
                    content += tabs;
                    tabs.append(1uz, '\t');
                    content += "{ @ ";
                    token.start().stringify(content);
                break;
                case Forken::EndNode:
                    if(tabs.size() < 2uz)
                    {
                        content += "\ninsufficient tab space";
                        return false;
                    }
                    tabs.pop_back();
                    content += tabs;
                    content += "} @ ";
                    token.start().stringify(content);
                break;
                case Forken::Unit:
                    content += tabs;
                    content += "unit @ ";
                    token.start().stringify(content);
                break;
                case Forken::Identifier:
                    content += tabs;
                    const std::string_view named = token.named(lexer.named_tokens());
                    content += named;
                    content += " @ [";
                    token.start().stringify(content);
                    content += "];[";
                    (token.start() + named.size()).stringify(content);
                    content.append(1uz, ']');
            }
        content += "\n}";
        return Core::File::Write(path, content);
    }
}