#include "Settings.h"
#include "API_ActorValueGenerator.h"

namespace ClipGeneratorHandler
{

    RE::BShkbAnimationGraph* GetGraphFromCharacter(RE::hkbCharacter* a_hkbCharacter)
    {
        if (!a_hkbCharacter) { return nullptr; }

        return SKSE::stl::adjust_pointer<RE::BShkbAnimationGraph>(a_hkbCharacter, -0xC0);
    }

    static constexpr uint32_t hash(const char* data, const size_t size) noexcept
    {
        uint32_t hash = 5381;

        for (const char* c = data; c < data + size; ++c)
        {
            hash = ((hash << 5) + hash) + (unsigned char)*c;
        }

        return hash;
    }

    constexpr uint32_t operator"" _h(const char* str, size_t size) noexcept
    {
        return hash(str, size);
    }

    void ProcessClipGeneratorUpdate(RE::hkbClipGenerator* a_clipGenerator, const RE::hkbContext& a_context, float a_timesteps);

    inline static REL::Relocation<decltype(ProcessClipGeneratorUpdate)> _ProcessClipGeneratorUpdate;

    void ProcessClipGeneratorUpdate(RE::hkbClipGenerator* a_clipGenerator, const RE::hkbContext& a_context, float a_timesteps)
    {
        if (a_context.character && a_clipGenerator)
        {
            if (auto graph = GetGraphFromCharacter(a_context.character))
            {
                bool reverseSpeedMult = false;

                switch (hash(graph->projectName.data(), graph->projectName.length()))
                {
                case "FirstPerson"_h:
                case "DefaultMale"_h:
                case "DefaultFemale"_h:
                {
                    switch (hash(a_clipGenerator->name.data(), a_clipGenerator->name.length()))
                    {
                    case "H2H_Equip"_h:
                    case "H2H_Dual_Equip"_h:
                    case "H2H_Unequip"_h:
                    case "H2H_Dual_Unequip"_h:

                    case "2HM_Equip"_h:
                    case "2HM_Unequip"_h:

                    case "2HW_Equip"_h:
                    case "2HW_Unequip"_h:

                    case "Dag_Equip"_h:
                    case "Dag_Dual_Equip"_h:
                    case "Dag_Unequip"_h:
                    case "Dag_Dual_Unequip"_h:

                    case "1HM_Equip"_h:
                    case "1HM_Dual_Equip"_h:
                    case "1HM_Unequip"_h:
                    case "1HM_Dual_Unequip"_h:

                    case "1HM_BoundSwordEquip"_h:

                    case "Axe_Equip"_h:
                    case "Axe_Dual_Equip"_h:
                    case "Axe_Unequip"_h:
                    case "Axe_Dual_Unequip"_h:

                    case "Mac_Equip"_h:
                    case "Mac_Dual_Equip"_h:
                    case "Mac_Unequip"_h:
                    case "Mac_Dual_Unequip"_h:

                    case "Bow_Equip"_h:
                    case "Bow_Unequip"_h:

                    case "Bow_BoundBowEquip"_h:

                    case "CrossBow_Equip"_h:
                        break;

                    case "CrossBow_Unequip"_h:
                        reverseSpeedMult = true;
                        break;

                    default:
                        return _ProcessClipGeneratorUpdate(a_clipGenerator, a_context, a_timesteps);
                    }

                    break;
                }

                default:
                    return _ProcessClipGeneratorUpdate(a_clipGenerator, a_context, a_timesteps);
                }

                auto avOwner = graph->holder->AsActorValueOwner();

                static const float baseEquipSpeedBonus = Settings::GetSingleton()->baseEquipSpeedBonus;
                static const bool attackSpeedToEquipSpeed = Settings::GetSingleton()->attackSpeedToEquipSpeed;

                float weaponSpeedMult = 1.0f;
                if (attackSpeedToEquipSpeed)
                {  
                    weaponSpeedMult = avOwner->GetActorValue(RE::ActorValue::kWeaponSpeedMult);
                }

                float equipSpeed = 0.0f;
                static const AVG::ExtraValue equipSpeedAV("EquipSpeed");
                RE::ActorValue av = equipSpeedAV.get();
                if (av != RE::ActorValue::kNone) 
                {
                    equipSpeed = avOwner->GetActorValue(av);
                }

                if (reverseSpeedMult)
                {
                    weaponSpeedMult = -weaponSpeedMult;
                    equipSpeed = -equipSpeed;
                }

                a_clipGenerator->playbackSpeed = baseEquipSpeedBonus + weaponSpeedMult + equipSpeed;
            }
        }

        return _ProcessClipGeneratorUpdate(a_clipGenerator, a_context, a_timesteps);
    }

    bool InstallHook()
    {
        REL::Relocation<uintptr_t> vtblhkbClipGenerator{ RE::VTABLE_hkbClipGenerator[0] };
        _ProcessClipGeneratorUpdate = vtblhkbClipGenerator.write_vfunc(0x05, ProcessClipGeneratorUpdate);

        return true;
    }
}

void Listener(SKSE::MessagingInterface::Message* message) noexcept
{
    if (message->type == SKSE::MessagingInterface::kDataLoaded) {
        if (!GetModuleHandleW(L"ComprehensiveAttackRatePatch.dll")) {
            logger::warn("Comprehensive Attack Rate Patch not detected. Skipped hook installation");
            return;
        }
        
        ClipGeneratorHandler::InstallHook();
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    REL::Module::reset();

    Init(skse);

    const auto plugin{ SKSE::PluginDeclaration::GetSingleton() };
    const auto name{ plugin->GetName() };
    const auto version{ plugin->GetVersion() };

    logger::init();

    logger::info("{} {} is loading...", name, version);

    Settings::GetSingleton()->LoadSettings();

    if (const auto messaging{ SKSE::GetMessagingInterface() }; !messaging->RegisterListener(Listener)) {
        return false;
    }

    logger::info("{} has finished loading.", name);
    logger::info("");

    return true;
}