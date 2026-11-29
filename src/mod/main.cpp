#include "exlaunch.hpp"
#include "logger/logger.h"
#include "oe.h"
#include "ui/ui.h"

HOOK_DEFINE_TRAMPOLINE(MainInitHook){
    static void Callback(){
        Logger::log(MODULE_NAME " iniciado en v4.0.0!\n");
        Orig();
    }
};

extern "C" void exl_main(void* x0, void* x1) {
    envSetOwnProcessHandle(exl::util::proc_handle::Get());
    exl::hook::Initialize();

    uintptr_t nnMainAddr = 0;
    if (R_SUCCEEDED(nn::ro::LookupSymbol(&nnMainAddr, "nnMain")) && nnMainAddr != 0) {
        MainInitHook::InstallAtPtr(nnMainAddr);
    }

    exl_imgui_main();
    setup_ui();
}

extern "C" NORETURN void exl_exception_entry() {
    EXL_ABORT(0x420);
}
