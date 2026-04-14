#include <stdio.h>
#include <stdint.h>
#include <dlfcn.h>

#include "NDS.h"
#include "NDSCart.h"

extern void(*nyx_init)();
extern void(*fast_exit)();

static const uint8_t test_rom[] = {
#embed "../../harness/harness.nds"
};

void nyx_init_dummy() {
    printf("nyx_init called\n");
}

void fast_exit_dummy() {
    printf("fast_exit called\n");
}

int main() {
    void* ld_preload_fuzz = dlopen("ld_preload_fuzz.so", RTLD_LAZY);
    if (ld_preload_fuzz) {
        printf("Nyx found\n");
        nyx_init = (void(*)()) dlsym(ld_preload_fuzz, "nyx_init");
        if (!nyx_init) {
            printf("Failed to find nyx_init in ld_preload_fuzz.so: %s\n", dlerror());
            return 1;
        }

        fast_exit = (void(*)()) dlsym(ld_preload_fuzz, "fast_exit");
        if (!fast_exit) {
            printf("Failed to find fast_exit in ld_preload_fuzz.so: %s\n", dlerror());
            return 1;
        }
    } else {
        printf("Using dummy nyx functions (failed to import: %s)\n", dlerror());
        nyx_init = nyx_init_dummy;
        fast_exit = fast_exit_dummy;
    }

    printf("Creating DS instance\n");
    auto nds = new melonDS::NDS();

    melonDS::NDSCart::NDSCartArgs args = {};
    auto cart = melonDS::NDSCart::ParseROM(test_rom, sizeof(test_rom));
    nds->NDSCartSlot.SetCart(std::move(cart));

    if (!nds->CartInserted()) {
        printf("Failed to insert cart\n");
        delete nds;
        return 1;
    }

    nds->Reset();
    nds->SetupDirectBoot("harness");
    nds->Start();
    while (nds->IsRunning())
        nds->RunFrame();

    // Probably never gonna get here
    printf("Destroying DS instance\n");
    delete nds;

    return 0;
}
