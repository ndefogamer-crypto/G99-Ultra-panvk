#ifndef G99_AUTO_PROFILE_H
#define G99_AUTO_PROFILE_H

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include <unistd.h>
#include <sched.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PROFILE_UNIVERSAL_SAFE = 0,
    PROFILE_PC_DXVK,
    PROFILE_PS4_EMU,
    PROFILE_SWITCH_EMU,
    PROFILE_PS2_PS3_VITA,
    PROFILE_NINTENDO_RETRO
} G99ProfileType;

typedef struct {
    G99ProfileType type;
    uint32_t vendor_id;
    uint32_t device_id;
    const char *device_name;
    int force_fp16;
    int relaxed_sync;
    int no_error;
} G99DeviceProfile;

typedef struct {
    const char *keyword;
    G99DeviceProfile profile;
} G99LookupEntry;

static const G99LookupEntry G99_PROFILE_TABLE[] = {
    /* Native Android Ports & PC Emulators (Includes Fuzzy NS Trainer GTA 5 & XHYN) */
    { "nstrainer",   { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "fuzzy",       { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "gtav",        { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "gta5",        { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "playgtav",    { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "xhyn",        { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "winlator",    { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "ludashi",     { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "mobox",       { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "gamehub",     { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "gamenative",  { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "bannerlator", { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "panplay",     { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "droiddeck",   { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "micewine",    { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "horizon",     { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { "darkos",      { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },
    { ".exe",        { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1 } },

    /* PlayStation 4 Emulators (Safe error handling enabled for AMD GCN -> SPIR-V stability) */
    { "shadps4",     { PROFILE_PS4_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0 } },
    { "bachata",     { PROFILE_PS4_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0 } },
    { "onrps4",      { PROFILE_PS4_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0 } },
    { "kiteps4",     { PROFILE_PS4_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0 } },

    /* Nintendo Switch & Switch 2 Emulators */
    { "eden",        { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },
    { "yuzu",        { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },
    { "sudachi",     { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },
    { "citron",      { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },
    { "uzuy",        { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },
    { "nyushu",      { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },
    { "skyline",     { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },
    { "strato",      { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },
    { "hokkaido",    { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Tuned)",   1, 1, 1 } },

    /* PlayStation 1/2/3/Vita & Xbox / Xbox 360 Emulators */
    { "duckstation", { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "armsx2",      { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "aethersx2",   { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "nethersx2",   { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "armsx3",      { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "rpcs3",       { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "aps3e",       { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "vita3k",      { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "mucore",      { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "hakux",       { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "xanite",      { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },
    { "xendroid",    { PROFILE_PS2_PS3_VITA,   0x13B5, 0x9090, "Mali-G57 MC2 (Console Tuned)",  1, 1, 1 } },

    /* Nintendo Wii U, GameCube, Wii, 3DS, DS, N64, Sega & Retro */
    { "cemu",        { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "dolphin",     { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "citra",       { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "lime3ds",     { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "azahar",      { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "melonds",     { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "drastic",     { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "ppsspp",      { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "mupen64",     { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "flycast",     { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "yaba",        { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "retroarch",   { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } },
    { "lemuroid",    { PROFILE_NINTENDO_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",     1, 1, 1 } }
};

/* Pin background shader compiler workers to efficiency cores (0-5) so Cortex-A76 (6-7) stay stutter-free */
static inline void g99_pin_compiler_thread(void) {
#if defined(__linux__) && defined(CPU_SET)
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(0, &cpuset);
    CPU_SET(1, &cpuset);
    CPU_SET(2, &cpuset);
    CPU_SET(3, &cpuset);
    CPU_SET(4, &cpuset);
    CPU_SET(5, &cpuset);
    sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
#endif
}

static inline void g99_restore_all_cores(void) {
#if defined(__linux__) && defined(CPU_SET)
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    for (int cpu = 0; cpu < 8; cpu++) {
        CPU_SET(cpu, &cpuset);
    }
    sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
#endif
}

static inline G99DeviceProfile g99_detect_profile_with_vk(const char *vk_app_name, const char *vk_engine_name) {
    static int is_cached = 0;
    static G99DeviceProfile cached_profile = {
        PROFILE_UNIVERSAL_SAFE, 0x13B5, 0x9090, "ARM Mali-G57 MC2 (G99 Universal)", 1, 1, 1
    };

    if (is_cached) {
        return cached_profile;
    }

    char combined[1024] = {0};
    size_t out_idx = 0;

    const char *vk_inputs[2] = { vk_engine_name, vk_app_name };
    for (int v = 0; v < 2; v++) {
        if (vk_inputs[v] != NULL) {
            const char *src = vk_inputs[v];
            while (*src && out_idx < sizeof(combined) - 2) {
                combined[out_idx++] = (char)tolower((unsigned char)*src++);
            }
            combined[out_idx++] = ' ';
        }
    }

    if (strstr(combined, "dxvk") || strstr(combined, "vkd3d") ||
        strstr(combined, "zink") || strstr(combined, "wine")) {
        G99DeviceProfile pc = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1 };
        cached_profile = pc;
        is_cached = 1;
        return cached_profile;
    }

    if (strstr(combined, "shadps4") || strstr(combined, "bachata")) {
        G99DeviceProfile ps4 = { PROFILE_PS4_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)", 1, 1, 0 };
        cached_profile = ps4;
        is_cached = 1;
        return cached_profile;
    }

    char cmdline[1024] = {0};
    FILE *f = fopen("/proc/self/cmdline", "rb");
    if (f) {
        size_t n = fread(cmdline, 1, sizeof(cmdline) - 1, f);
        fclose(f);
        size_t pos = 0;
        while (pos < n && out_idx < sizeof(combined) - 2) {
            const char *arg = &cmdline[pos];
            size_t arg_len = strlen(arg);
            if (arg_len > 0) {
                const char *base = arg;
                for (size_t k = 0; k < arg_len; k++) {
                    if (arg[k] == '/' || arg[k] == '\\') {
                        base = &arg[k + 1];
                    }
                }
                while (*base && out_idx < sizeof(combined) - 2) {
                    combined[out_idx++] = (char)tolower((unsigned char)*base++);
                }
                combined[out_idx++] = ' ';
            }
            pos += arg_len + 1;
        }
    }
    combined[out_idx] = '\0';

    size_t table_count = sizeof(G99_PROFILE_TABLE) / sizeof(G99_PROFILE_TABLE[0]);
    for (size_t i = 0; i < table_count; i++) {
        if (strstr(combined, G99_PROFILE_TABLE[i].keyword) != NULL) {
            cached_profile = G99_PROFILE_TABLE[i].profile;
            break;
        }
    }

    is_cached = 1;
    return cached_profile;
}

static inline G99DeviceProfile g99_detect_profile(void) {
    return g99_detect_profile_with_vk(NULL, NULL);
}

/* Automatic Driver Constructor: Injects FristOneRR + Mesa 27 + Valhall + PS4/Switch/PC cache & stability flags */
__attribute__((constructor))
static void g99_driver_bootstrap(void) {
    /* Unlock full Vulkan 1.3 & 1.4 features on Mali-G57 Valhall */
    setenv("PAN_I_WANT_A_BROKEN_VULKAN_DRIVER", "1", 0);

    /* 4GB Persistent Single-File Disk Shader & GLSL Cache (Eliminates repeat camera-turn stutter) */
    setenv("MESA_SHADER_CACHE_DISABLE", "false", 1);
    setenv("MESA_SHADER_CACHE_MAX_SIZE", "4G", 0);
    setenv("MESA_GLSL_CACHE_DISABLE", "false", 1);
    setenv("MESA_GLSL_CACHE_MAX_SIZE", "4G", 0);
    setenv("MESA_DISK_CACHE_SINGLE_FILE", "1", 0);

    /* Zero-Overhead Debug Silencing */
    setenv("PAN_MESA_DEBUG", "none", 0);
    setenv("VK_LOADER_DEBUG", "none", 0);
    setenv("MESA_EXTENSION_MAX_YEAR", "2026", 0);

    /* Profile-Specific Stability Guard (Keeps safe error checks on PS4, enables MESA_NO_ERROR elsewhere) */
    G99DeviceProfile prof = g99_detect_profile();
    if (prof.no_error) {
        setenv("MESA_NO_ERROR", "1", 0);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* G99_AUTO_PROFILE_H */

