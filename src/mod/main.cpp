#include "exlaunch.hpp"
#include "fs/fs_mount.hpp"
#include "logger/logger.h"
#include "oe.h"
#include "ui/ui.h"
#include "features/features.h"
#include "checks.hpp"

HOOK_DEFINE_TRAMPOLINE(MainInitHook){
    static void Callback(){
        R_ABORT_UNLESS(nn::fs::MountSdCardForDebug("sd"));

        Logger::log(MODULE_NAME " cargado correctamente!\n");

        nn::oe::DisplayVersion display_version{};
        nn::oe::GetDisplayVersion(&display_version);
        Logger::log("Version detectada: %s\n", display_version.name);

        Orig();
    }
};

extern "C" void exl_main(void* x0, void* x1) {
    envSetOwnProcessHandle(exl::util::proc_handle::Get());
    exl::hook::Initialize();

    MainInitHook::InstallAtSymbol("nnMain");

    exl_imgui_main();
    setup_ui();
    exl_features_main();
}

extern "C" NORETURN void exl_exception_entry() {
    EXL_ABORT(0x420);
}
