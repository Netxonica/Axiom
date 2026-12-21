// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Folder.hpp"

namespace Axiom::Core::Folder
{
    [[nodiscard]] auto Exists(const std::filesystem::path& path) noexcept -> bool
    {
        return std::filesystem::is_directory(path);
    }

    [[nodiscard]] auto Create(const std::filesystem::path& path) noexcept -> bool
    {
        return std::filesystem::create_directory(path);
    }
}