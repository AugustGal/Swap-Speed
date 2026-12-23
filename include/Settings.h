#pragma once

class Settings
{
public:
    static Settings* GetSingleton();

    void LoadSettings() noexcept;

    inline static bool debug_logging{};
    
    float baseEquipSpeedBonus;
    bool attackSpeedToEquipSpeed;
};