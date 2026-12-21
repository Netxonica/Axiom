// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_identifier
#define axiom_header_guard_core_identifier
#include <string_view>
#include "Core/Sets.hpp"

namespace Axiom::Core
{
    [[nodiscard]] constexpr auto Identifier(const std::string_view content) noexcept -> bool
    {
        bool first = true;
        for(const char character : content)
        {
            if(first)
                switch(character)
                {
                    default:
                        return false;
                    case '_':
                    case $axiom_alpha:
                        first = false;
                }
            else
                switch(character)
                {
                    default:
                        return false;
                    case '_':
                    case $axiom_alphanumeric:
                    break;
                }
        }
        return true;
    }
}

#endif