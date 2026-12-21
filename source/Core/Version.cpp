// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Version.hpp"
#include <print>
#include "Core/Host.hpp"
#include "Core/Style.hpp"

namespace Axiom::Core
{
    auto Version() noexcept -> void
    {
        const std::optional<Host> host = Host::construct();
        if(host.has_value())
        {
            static constexpr std::string_view tabs = "    ";
            std::println(stdout, "\n{}{}{}VERSION:{}\n{}{}Architecture: {}{}{}\n{}System:   {}{}{}"
            , Style::Bold, Style::Italic, Style::Data, Style::Normal, tabs, Style::Path, Style::
            Token, Stringify(host->architecture()), Style::Path, tabs, Style::Token, tabs,
            Stringify(host->system()));
        }
    }
}