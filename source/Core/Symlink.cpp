// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Symlink.hpp"

namespace Axiom::Core::Symlink
{
    [[nodiscard]] auto Check(const std::filesystem::path& path) noexcept -> bool
    {
        return std::filesystem::is_symlink(path);
    }
}