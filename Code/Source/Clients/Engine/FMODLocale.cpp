#include "FMODLocale.h"

#include <AzCore/Utils/Utils.h>
#include <AzCore/JSON/document.h>
#include <AzCore/JSON/error/en.h>

#include "ConfigFMOD.h"

namespace AudioEngineFMOD
{

bool CFMODLocale::LoadLanguagesFile()
{
    m_languages.clear();

    auto languagePath = AZ::IO::FixedMaxPath { AZ::IO::FixedMaxPath(Constants::DefaultFMODRootPath) / "Languages.json" };
    auto outcome = AZ::Utils::ReadFile(languagePath.c_str());
    if(!outcome.IsSuccess())
    {
        AZ_Warning("FMODAudioSystem", false, "We couldn't load language file '%s'", languagePath.c_str());
        return false;
    }

    auto jsonContent = outcome.GetValue();
    rapidjson::Document doc;
    doc.Parse<rapidjson::kParseCommentsFlag>(jsonContent.data(), jsonContent.size());

    if(doc.HasParseError())
    {
        AZ_Error("AudioSystemEditor_FMOD", false, "Failed to parse FMOD Project file JSON: %s", rapidjson_ly::GetParseError_En(doc.GetParseError()));
        return false;
    }

    if(doc.IsObject())
    {
        const auto& root = doc.GetObject();
        if(root.HasMember("languages") && root["languages"].IsArray())
        {
            for(const auto& lang : root["languages"].GetArray())
            {
                m_languages.emplace(LocalStr(lang["name"].GetString()),
                                    LocalStr(lang["code"].GetString()));
            }
        }

        if(root.HasMember("default"))
        {
            m_currentLanguage = root["default"].GetString();
        }

        return true;
    }

    return false;
}


bool CFMODLocale::SetCurrentLanguage(const char *language)
{
    if(AZ::StringFunc::Equal(language, m_currentLanguage.c_str()))
    {
        return true;
    }

    auto match = m_languages.find(language);
    if(match != m_languages.end())
    {
        m_currentLanguage = language;
        return true;
    }

    return false;
}


const char *CFMODLocale::GetCurrentLanguage()
{
    return m_currentLanguage.c_str();
}


const char *CFMODLocale::GetCurrentCode()
{
    auto match = m_languages.find(m_currentLanguage);
    if(match != m_languages.end())
    {
        return match->second.c_str();
    }

    return nullptr;
}

}