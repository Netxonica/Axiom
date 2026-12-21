// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_style
#define axiom_header_guard_core_style
#include <string_view>

namespace Axiom::Core::Style
{
    inline constexpr std::string_view Normal = "\033[0m", Bold = "\033[1m", Italic = "\033[3m",
    Problem = "\033[31m", Path = "\033[32m", Data = "\033[34m", Numeric = "\033[35m", Token =
    "\033[36m";
}

#endif