// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/CLI.hpp"
#include <cstdlib>
#include "Core/Help.hpp"
#include "Core/Error.hpp"
#include "Core/Create.hpp"
#include "Core/Version.hpp"
#include "Core/Compile.hpp"
#include "Core/Identifier.hpp"

namespace Axiom::Core
{
    [[noreturn]] auto CLI(int argc, char** argv) noexcept -> void
    {
        switch(argc)
        {
            default:
                Error{1uz}.report();
                Help();
            break;
            case 0:
            case 1:
                Error{2uz}.report();
                Help();
            break;
            case 2:
            {
                const std::string_view command{argv[1]};
                if(command == "create")
                {
                    Error{3uz}.report();
                    Help();
                }
                else if(command == "compile")
                {
                    Error{4uz}.report();
                    Help();
                }
                else if(command == "help")
                    Help();
                else if(command == "version")
                    Version();
                else
                {
                    Error{5uz, command}.report();
                    Help();
                }
            }
            break;
            case 3:
                const std::string_view command{argv[1]}, name{argv[2]};
                if(command == "compile")
                {
                    if(Identifier(name))
                        Compile(name);
                    else
                    {
                        Error{12uz, name}.report();
                        Help();
                    }
                }
                else if(command == "create")
                {
                    if(Identifier(name))
                        Create(name);
                    else
                    {
                        Error{11uz, name}.report();
                        Help();
                    }
                }
                else if(command == "help")
                {
                    Error{9uz, name}.report();
                    Help();
                }
                else if(command == "version")
                {
                    Error{10uz, name}.report();
                    Help();
                }
                else
                {
                    Error{5uz, command}.report();
                    Help();
                }
        }
        std::exit(0);
    }
}