#include "moi_plugin.h"
#ifdef MOI_MACOS
#include <dlfcn.h>
static void *engine;
#define REGISTER(name) moi_plugin_bind(#name, dlsym(engine, #name))
#else
extern int moi_codes_make(int, const unsigned char *, int, int, unsigned char *, int, int *);
extern int moi_codes_read(const unsigned char *, int, int, int, int, int, unsigned char *, int, int *);
#define REGISTER(name) moi_plugin_bind(#name, (void *)name)
#endif

static void start(SDL_Window *window) {
    (void)window;
#ifdef MOI_MACOS
    if (!engine) engine = dlopen("@executable_path/../Frameworks/libmoicodes.dylib", RTLD_LOCAL | RTLD_NOW);
    if (!engine) engine = dlopen("@executable_path/lib/libmoicodes.dylib", RTLD_LOCAL | RTLD_NOW);
    if (!engine) { SDL_Log("moi-barcode: %s", dlerror()); return; }
#endif
    REGISTER(moi_codes_make);
    REGISTER(moi_codes_read);
}
const MoiPluginV2 moi_moi_barcode_plugin = { .init = start };
