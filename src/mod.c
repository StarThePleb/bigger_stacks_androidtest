#include <modtopia/modtopia.h>
#include <stdint.h>

MT_DECLARE_MOD()

static const MtHost *g_host = NULL;
static MtMod *g_mod = NULL;
static volatile uint32_t g_max_stack = 255;

static void update_setting(void) {
    double v = g_host->config_number(g_mod, "size");
    uint32_t clamped = (v < 10.0) ? 10u : (v > 255.0 ? 255u : (uint32_t)v);
    g_max_stack = clamped;
}

static void on_config_changed(MtMod *mod, const char *key, void *user) {
    (void)mod; (void)key; (void)user;
    update_setting();
}

static int on_max_stack(MtHookCtx *ctx, void *user) {
    (void)user;
    uint64_t row_ptr = g_host->reg_get(ctx, 8);
    uint16_t vanilla = 0;
    if (row_ptr != 0 && g_host->mem_read(row_ptr, &vanilla, sizeof(vanilla)) == MT_OK) {
        uint32_t cfg = g_max_stack;
        uint16_t next = (cfg > (uint32_t)vanilla) ? (uint16_t)cfg : vanilla;
        if (next != vanilla) {
            g_host->mem_write(row_ptr, &next, sizeof(next));
        }
    }
    return MT_CONTINUE;
}

MT_EXPORT int mod_init(const MtHost *host, MtMod *mod) {
    g_host = host;
    g_mod = mod;
    update_setting();

    host->on_config_changed(mod, on_config_changed, NULL);
    host->hook(mod, "max_stack", on_max_stack, NULL);
    return MT_OK;
}
