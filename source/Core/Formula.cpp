// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Formula.hpp"
#include "Core/File.hpp"
#include "Core/Error.hpp"
#include "Core/Folder.hpp"

namespace Axiom::Core
{
    [[nodiscard]] auto Formula::construct(const std::string_view name) noexcept -> std::optional<
    Formula>
    {
        std::filesystem::path path{name};
        path += ".formula";
        std::filesystem::path cache = path / ".cache", output = path / "output", source = path /
        "source", forge = path / name;
        forge += ".forge";
        if(not Folder::Exists(path))
        {
            Error{20uz, name, path.string().c_str()}.report();
            return std::nullopt;
        }
        else if(not Folder::Exists(cache))
        {
            Error{21uz, name, cache.string().c_str()}.report();
            return std::nullopt;
        }
        else if(not Folder::Exists(output))
        {
            Error{22uz, name, output.string().c_str()}.report();
            return std::nullopt;
        }
        else if(not Folder::Exists(source))
        {
            Error{23uz, name, source.string().c_str()}.report();
            return std::nullopt;
        }
        else if(not File::Exists(forge))
        {
            Error{24uz, name, forge.string().c_str()}.report();
            return std::nullopt;
        }
        return Formula{std::move(cache), std::move(output), std::move(source), std::move(forge)};
    }
}