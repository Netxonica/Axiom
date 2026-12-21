// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Compile.hpp"
#include "Core/File.hpp"
#include "Core/Host.hpp"
#include "Forge/Forge.hpp"
#include "Core/Formula.hpp"
#include <print>

namespace Axiom::Core
{
    auto Compile(const std::string_view name) noexcept -> void
    {
        if(const std::optional<Formula> formula = Formula::construct(name); formula.has_value())
            if(const std::optional<Host> host = Host::construct(); host.has_value())
                if(const std::optional<std::string> forge = File::Read(formula->forge()); forge.
                has_value())
                    if(const Lexer<Forge::Forken, Forge::LexerError> forge_lexical = Forge::
                    LexicalTransformation(*forge); Forge::LexicalRepresentation(formula->forge(),
                    formula->forge_lexical(name), forge_lexical))
                    {
                        if(not forge_lexical.ok())
                        {
                            std::string content;
                            for(const Forge::LexerError& error : forge_lexical.errors())
                                error.report(formula->forge(), content);
                            content.append(1uz, '\n');
                            std::println(stderr, "{}", content);
                        }
                        else if(const std::expected<Forge::Units, int> units = Forge::
                        ParsingTransformation(forge_lexical); units.has_value())
                        {

                            std::println("\nsuccessful compilation!!!\n");
                        }
                    }
    }
}