// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_folder
#define axiom_header_guard_core_folder
#include <filesystem>

namespace Axiom::Core::Folder
{
    [[nodiscard]] auto Exists(const std::filesystem::path& path) noexcept -> bool;

    [[nodiscard]] auto Create(const std::filesystem::path& path) noexcept -> bool;
}

#endif