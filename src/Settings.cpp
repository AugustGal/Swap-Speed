#include "Settings.h"
#include "SimpleIni.h"

Settings* Settings::GetSingleton()
{
    static Settings settings;
    return &settings;
}

void Settings::LoadSettings() noexcept
{
    logger::info("Loading settings");

    CSimpleIniA ini;

    ini.SetUnicode();
    ini.LoadFile(R"(.\Data\SKSE\Plugins\DynamicEquipSpeed.ini)");

    debug_logging = ini.GetBoolValue("Debug", "Log");

    if (debug_logging) {
        spdlog::set_level(spdlog::level::debug);
        logger::debug("Debug logging enabled");
    }

    baseEquipSpeedBonus = std::stof(ini.GetValue("Settings", "equipSpeedBonus", "0.0"));
    attackSpeedToEquipSpeed = ini.GetBoolValue("Settings", "attackSpeedToEquipSpeed", true);

    logger::info("Loaded settings");
}