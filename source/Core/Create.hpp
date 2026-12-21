// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_create
#define axiom_header_guard_core_create
#include <string_view>

namespace Axiom::Core
{
    auto Create(const std::string_view name) noexcept -> void;
}

#endif