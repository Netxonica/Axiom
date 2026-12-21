// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Help.hpp"
#include <print>
#include "Core/Style.hpp"

namespace Axiom::Core
{
    auto Help() noexcept -> void
    {
        static constexpr std::string_view tabs = "    ", dtabs = "        ";
        std::println(stderr,
        "\n{}{}Usage:{} axiom{}{}{} [COMMAND]\n\n{}COMMAND:{}\n{}{}help {}{}{}- {}This exact same "
        "help message\n{}{}version  {}{}{}- {}Prints information about the running Axiom compiler "
        "instance\n{}{}lsp  {}{}{}- {}Initializes the LSP server (meant to be run by an LSP client"
        ")\n{}{}create  {}{}{}{}NAME {}{}- {}Creates a new Axiom project with the specified {}{}{}"
        "NAME{}\n{}{}compile {}{}{}{}NAME {}{}- {}Compiles an existing Axiom project with the "
        "specified {}{}{}NAME\n\n{}NAME{}{}{}:\n{}{}An identifier that satisfies the following "
        "regular expression: {}{}{}^[A-Za-z_][A-Za-z0-9_]*${}\n", Style::Bold, Style::Path, Style::
        Data, Style::Bold, Style::Normal, Style::Bold, Style::Path, Style::Normal, tabs, Style::
        Data, dtabs, Style::Normal, Style::Path, Style::Normal, tabs, Style::Data, tabs, Style::
        Normal, Style::Path, Style::Normal, tabs, Style::Data, dtabs, Style::Normal, Style::Path,
        Style::Normal, tabs, Style::Data, Style::Normal, Style::Path, Style::Bold, Style::Italic,
        Style::Normal, Style::Path, Style::Normal, Style::Path, Style::Bold, Style::Italic, Style::
        Normal, tabs, Style::Data, Style::Normal, Style::Path, Style::Bold, Style::Italic, Style::
        Normal, Style::Path, Style::Normal, Style::Path, Style::Bold, Style::Italic, tabs, Style::
        Normal, Style::Path, Style::Bold, Style::Normal, dtabs, Style::Data, Style::Bold, Style::
        Italic, Style::Normal);
    }
}