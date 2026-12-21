// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_compile
#define axiom_header_guard_core_compile
#include <string_view>

namespace Axiom::Core
{
    auto Compile(const std::string_view name) noexcept -> void;
}

#endif