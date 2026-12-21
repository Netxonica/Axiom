// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Create.hpp"
#include <print>
#include <string>
#include "Core/File.hpp"
#include "Core/Style.hpp"
#include "Core/Error.hpp"
#include "Core/Folder.hpp"
#include "Core/Symlink.hpp"

namespace Axiom::Core
{
    auto Create(const std::string_view name) noexcept -> void
    {
        std::string path{name};
        path += ".formula/";
        const std::string cache = path + ".cache", output = path + "output", source = path +
        "source", forge = path + name + ".forge";
        if(Symlink::Check(path) or Folder::Exists(path))
            Error{14uz, name, path}.report();
        else if(not Folder::Create(path))
            Error{15uz, name, path}.report();
        else if(not Folder::Create(cache))
            Error{16uz, name, cache}.report();
        else if(not Folder::Create(output))
            Error{17uz, name, output}.report();
        else if(not Folder::Create(source))
            Error{18uz, name, source}.report();
        else if(not File::Write(forge, std::string{"unit "} + name + "\n{\n    \n}"))
            Error{19uz, name, forge}.report();
        else
            std::println(stdout, "the project {}{}{} was successfully created at {}{}{}", Style::
            Data, name, Style::Normal, Style::Path, path, Style::Normal);
    }
}