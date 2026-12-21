// Copyright 2026 Netxonica. All Rights Reserved.
#include "Core/Host.hpp"
#ifdef axiom_windows
#include <windows.h>
#else
#include <sys/utsname.h>
#endif
#include "Core/Error.hpp"

namespace Axiom::Core
{
    [[nodiscard]] auto Host::construct() noexcept -> std::optional<Host>
    {
        #ifdef axiom_windows
        SYSTEM_INFO info;
        GetNativeSystemInfo(&info);
        Architecture arch = Architecture::Amd64;
        switch(info.wProcessorArchitecture)
        {
            default:
                Error{6uz}.report();
                return std::nullopt;
            case PROCESSOR_ARCHITECTURE_AMD64:
            break;
            case PROCESSOR_ARCHITECTURE_ARM64:
                arch = Architecture::Arm64;
        }
        return Host(arch, System::Windows);
        #else
        utsname info;
        if(uname(&info) not_eq 0)
        {
            Error{7uz}.report();
            return std::nullopt;
        }
        const std::string_view machine = info.machine, sysname = info.sysname;
        Architecture arch = Architecture::Amd64;
        if(machine == "aarch64" or machine == "arm64")
            arch = Architecture::Arm64;
        else if(machine not_eq "x86_64" and machine not_eq "amd64" and machine not_eq "x64")
        {
            Error{6uz}.report();
            return std::nullopt;
        }
        System sys = System::Darwin;
        if(sysname == "Linux")
            sys = System::Linux;
        else if(sysname not_eq "Darwin")
        {
            Error{8uz}.report();
            return std::nullopt;
        }
        return Host(arch, sys);
        #endif
    }
}