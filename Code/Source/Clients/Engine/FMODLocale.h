#pragma once

#include <AzCore/Interface/Interface.h>
#include <AudioEngineFMOD/FMODLocaleInterface.h>
#include <AzCore/RTTI/RTTI.h>
#include <AzCore/std/containers/unordered_map.h>
#include <AzCore/std/string/fixed_string.h>

namespace AudioEngineFMOD
{
    class CFMODLocale : public AZ::Interface<IFMODLocale>::Registrar
    {
    public:
        AZ_RTTI(CFMODLocale, "{41CD814A-9050-4C1F-8CAE-29883003E9CB}", IFMODLocale);
        AZ_DISABLE_COPY_MOVE(CFMODLocale);

        CFMODLocale() = default;

        bool LoadLanguagesFile() override;
        bool SetCurrentLanguage(const char *language) override;
        const char *GetCurrentLanguage() override;
        const char *GetCurrentCode() override;
    private:
        using LocalStr = AZStd::fixed_string<128>;
        LocalStr m_currentLanguage;
        AZStd::unordered_map<LocalStr, LocalStr> m_languages;
    };

}