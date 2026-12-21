// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Error.hpp"
#include <print>
#include <string>
#include "Core/Style.hpp"

namespace Axiom::Core
{
    auto Error::report() noexcept -> void
    {
        std::string content{Style::Problem};
        content += "error";
        content += Style::Token;
        content += "[FRM";
        content += std::format("{:02}", m_code);
        content.append(1uz, ']');
        content += Style::Normal;
        content += ":\n\t";
        switch(m_code)
        {
            case 1uz:
                content += "too many arguments provided";
            break;
            case 2uz:
                content += "no arguments provided";
            break;
            case 3uz:
                content += "expected the ";
                content += Style::Bold;
                content += Style::Italic;
                content += Style::Path;
                content += "NAME";
                content += Style::Normal;
                content += " to create the project";
            break;
            case 4uz:
                content += "expected the ";
                content += Style::Bold;
                content += Style::Italic;
                content += Style::Path;
                content += "NAME";
                content += Style::Normal;
                content += " to compile the project";
            break;
            case 5uz:
                content += "unrecognized command ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
            break;
            case 6uz:
                content += "unknown host architecture";
            break;
            case 7uz:
                content += "couldn't retrieve the host information";
            break;
            case 8uz:
                content += "unknown host system";
            break;
            case 9uz:
                content += "unexpected argument ";
                content += Style::Path;
                content += m_message;
                content += Style::Normal;
                content += " for the ";
                content += Style::Data;
                content += "help";
                content += Style::Normal;
                content += " command";
            break;
            case 10uz:
                content += "unexpected argument ";
                content += Style::Path;
                content += m_message;
                content += Style::Normal;
                content += " for the ";
                content += Style::Data;
                content += "version";
                content += Style::Normal;
                content += " command";
            break;
            case 11uz:
                content += "the project creation failed because the ";
                content += Style::Bold;
                content += Style::Italic;
                content += Style::Path;
                content += "NAME ";
                content += Style::Normal;
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " is invalid";
            break;
            case 12uz:
                content += "the project compilation failed because the ";
                content += Style::Bold;
                content += Style::Italic;
                content += Style::Path;
                content += "NAME ";
                content += Style::Normal;
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " is invalid";
            break;
            case 13uz:
                content += "reading the file ";
                content += Style::Path;
                content += m_message;
                content += Style::Normal;
                content += " failed";
            break;
            case 14uz:
                content += "the project ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " couldn't be created because ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " already exists";
            break;
            case 15uz:
                content += "the project creation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the Formula folder ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " couldn't be created";
            break;
            case 16uz:
                content += "the project creation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the cache folder ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " couldn't be created";
            break;
            case 17uz:
                content += "the project creation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the output folder ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " couldn't be created";
            break;
            case 18uz:
                content += "the project creation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the source folder ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " couldn't be created";
            break;
            case 19uz:
                content += "the project creation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the Forge file ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " couldn't be created";
            break;
            case 20uz:
                content += "the project compilation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the Formula folder ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " wasn't found";
            break;
            case 21uz:
                content += "the project compilation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the cache folder ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " wasn't found";
            break;
            case 22uz:
                content += "the project compilation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the output folder ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " wasn't found";
            break;
            case 23uz:
                content += "the project compilation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the source folder ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " wasn't found";
            break;
            case 24uz:
                content += "the project compilation of ";
                content += Style::Data;
                content += m_message;
                content += Style::Normal;
                content += " failed because the Forge file ";
                content += Style::Path;
                content += m_data;
                content += Style::Normal;
                content += " wasn't found";
            break;
        }
        std::println(stderr, "{}", content);
    }
}