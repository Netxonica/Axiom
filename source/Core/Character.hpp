// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_character
#define axiom_header_guard_core_character
#include <string>

namespace Axiom
{
    constexpr auto visualize(const char character, std::string& content) noexcept -> void
    {
        switch(character)
        {
            default:
                content.append(1uz, character);
            break;
            case 0:
                content += "null";
            break;
            case 1:
                content += "start of heading";
            break;
            case 2:
                content += "start of text";
            break;
            case 3:
                content += "end of text";
            break;
            case 4:
                content += "end of transmission";
            break;
            case 5:
                content += "enquiry";
            break;
            case 6:
                content += "acknowledge";
            break;
            case 7:
                content += "bell";
            break;
            case 8:
                content += "backspace";
            break;
            case 9:
                content += "horizontal tabulation";
            break;
            case 10:
                content += "line feed";
            break;
            case 11:
                content += "vertical tabulation";
            break;
            case 12:
                content += "form feed";
            break;
            case 13:
                content += "carriage return";
            break;
            case 14:
                content += "shift out";
            break;
            case 15:
                content += "shift in";
            break;
            case 16:
                content += "data link escape";
            break;
            case 17:
                content += "device control one";
            break;
            case 18:
                content += "device control two";
            break;
            case 19:
                content += "device control three";
            break;
            case 20:
                content += "device control four";
            break;
            case 21:
                content += "negative acknowledge";
            break;
            case 22:
                content += "synchronous idle";
            break;
            case 23:
                content += "end of transmission block";
            break;
            case 24:
                content += "cancel";
            break;
            case 25:
                content += "end of medium";
            break;
            case 26:
                content += "substitute";
            break;
            case 27:
                content += "escape";
            break;
            case 28:
                content += "file separator";
            break;
            case 29:
                content += "group separator";
            break;
            case 30:
                content += "record separator";
            break;
            case 31:
                content += "unit separator";
            break;
            case 32:
                content += "space";
            break;
            case 127:
                content += "delete";
        }
    }
}

#endif