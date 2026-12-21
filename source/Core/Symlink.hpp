// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_symlink
#define axiom_header_guard_core_symlink
#include <filesystem>

namespace Axiom::Core::Symlink
{
    [[nodiscard]] auto Check(const std::filesystem::path& path) noexcept -> bool;
}

#endif