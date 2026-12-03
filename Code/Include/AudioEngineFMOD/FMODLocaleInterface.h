#pragma once

#include <AzCore/Interface/Interface.h>
#include <AzCore/RTTI/RTTI.h>

namespace AudioEngineFMOD
{
    class IFMODLocale
    {
    public:
        AZ_RTTI(IFMODLocale, "{4DBD6A8A-B1DC-46B2-AE1D-8AD89EF486CB}")
        virtual ~IFMODLocale() = default;

        virtual bool LoadLanguagesFile() = 0;
        virtual bool SetCurrentLanguage(const char* language) = 0;
        virtual const char* GetCurrentLanguage() = 0;
        virtual const char* GetCurrentCode() = 0;
    };
}