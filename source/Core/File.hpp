// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_file
#define axiom_header_guard_core_file
#include <string>
#include <optional>
#include <filesystem>
#include <string_view>

namespace Axiom::Core::File
{
    [[nodiscard]] auto Write(const std::filesystem::path& path, const std::string_view content)
    noexcept -> bool;

    [[nodiscard]] auto Exists(const std::filesystem::path& path) noexcept -> bool;

    [[nodiscard]] auto Read(const std::filesystem::path& path) noexcept -> std::optional<std::
    string>;
}

#endif