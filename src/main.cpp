#include "PCH.h"

static constexpr std::uint64_t EZ_CALC_ID = 917456;

// Replace 0x75 0x?? (JNZ to some address) to 0x90 0x90 (NOP NOP)
void PatchEncounterZones() {
    REL::Relocation<std::uintptr_t> funcBase{ REL::ID(EZ_CALC_ID) };

    std::uintptr_t targetAddr = funcBase.address() + 0x8E;
    uint8_t opcode;
    std::memcpy(&opcode, reinterpret_cast<void*>(targetAddr), sizeof(uint8_t));

    // 0x75 -> JNZ
    if (opcode != 0x75) {
        F4SE::stl::report_and_fail(
            fmt::format("Memory mismatch! Expected JNZ (75) at offset 0x8E, but found ({:02X}). "
                "The game version might be incompatible. Patch aborted.", opcode)
        );
    }

    uint8_t originalOffset;
    std::memcpy(&originalOffset, reinterpret_cast<void*>(targetAddr + 1), sizeof(uint8_t));

    // 0x90 0x90 -> NOP NOP
    const uint8_t replacement[] = { 0x90, 0x90 };
    REL::safe_write(targetAddr, replacement, sizeof(replacement));

    logger::info("Successfully patched JNZ {:02X} -> NOP NOP at offset 0x8E.", originalOffset);
}

void InitializeLog()
{
    auto path = logger::log_directory();
    if (!path) {
        stl::report_and_fail("Failed to find standard logging directory"sv);
    }

    auto fullPath = *path / "EncounterZonesUnlockedVR.log"sv;
    auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(fullPath.string(), true);

    auto log = std::make_shared<spdlog::logger>("global log"s, std::move(sink));

    log->set_level(spdlog::level::info);
    log->flush_on(spdlog::level::info);

    spdlog::set_default_logger(std::move(log));
    spdlog::set_pattern("[%H:%M:%S:%e] %v"s);

    logger::info("Encounter Zones Unlocked VR Loading...");
}

extern "C" DLLEXPORT bool F4SEAPI F4SEPlugin_Load(const F4SE::LoadInterface* a_f4se)
{
    REX::W32::Sleep(10000);
    InitializeLog();

    F4SE::Init(a_f4se);

    PatchEncounterZones();

    return true;
}

extern "C" DLLEXPORT bool F4SEAPI F4SEPlugin_Query(const F4SE::QueryInterface*, F4SE::PluginInfo* a_info)
{
    a_info->infoVersion = F4SE::PluginInfo::kVersion;
    a_info->name = "EncounterZonesUnlockedVR";
    a_info->version = 1;
    return true;
}

extern "C" DLLEXPORT constinit auto F4SEPlugin_Version = []() noexcept {
    F4SE::PluginVersionData data{};

    data.PluginVersion({ 1, 0, 0 });
    data.PluginName("EncounterZonesUnlockedVR");
    data.AuthorName("wnyyyy");
    data.UsesAddressLibrary(true);
    data.UsesSigScanning(false);
    data.IsLayoutDependent(true);
    data.HasNoStructUse(false);
    data.CompatibleVersions({ F4SE::RUNTIME_VR_1_2_72 });

    return data;
    }();