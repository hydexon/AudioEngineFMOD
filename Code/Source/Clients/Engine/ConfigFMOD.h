#pragma once

#include <AzCore/RTTI/ReflectContext.h>
#include <AzCore/std/string/string.h>

namespace AudioEngineFMOD
{
    namespace Constants
    {
        static constexpr const char DefaultFMODRootPath[] = "Assets/Audio/FMOD/";
        static constexpr const char DefaultFMODBanksPath[] = "Assets/Audio/FMOD/Banks/";
        static constexpr const char LocaleConfigFile[] = "FMODLocaleConfig.json";
        static constexpr const char BankExtension[] = ".bank";
        static constexpr const char MasterBank[] = "Master.bank";
        static constexpr const char MasterStringsBank[] = "Master.strings.bank";
    }

    const AZStd::string_view GetFMODBanksRootPath();
    void SetBanksRootPath(const AZStd::string_view path);

}