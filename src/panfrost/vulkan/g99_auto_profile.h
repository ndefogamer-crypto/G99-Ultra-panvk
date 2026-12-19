#ifndef G99_AUTO_PROFILE_H
#define G99_AUTO_PROFILE_H

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdint.h>
#include <ctype.h>
#include <unistd.h>
#include <sched.h>
#include <sys/stat.h>
#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PROFILE_UNIVERSAL_SAFE = 0,
    PROFILE_PC_DXVK,
    PROFILE_PS4_EMU,
    PROFILE_SWITCH_EMU,
    PROFILE_PS3_RSX,
    PROFILE_PS2_EMU,
    PROFILE_VITA_XBOX_RETRO
} G99ProfileType;

typedef struct {
    G99ProfileType type;
    uint32_t vendor_id;
    uint32_t device_id;
    const char *device_name;
    int force_fp16;
    int relaxed_sync;
    int no_error;
    int submit_thread;
} G99DeviceProfile;

typedef struct {
    const char *keyword;
    G99DeviceProfile profile;
} G99LookupEntry;

static const G99LookupEntry G99_PROFILE_TABLE[] = {
    /* Native Android Ports & PC Emulators (Includes Fuzzy NS Trainer GTA 5 & XHYN) */
    { "nstrainer",   { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "fuzzy",       { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "gtav",        { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "gta5",        { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "playgtav",    { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "xhyn",        { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "winlator",    { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "ludashi",     { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "mobox",       { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "gamehub",     { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "gamenative",  { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "bannerlator", { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "panplay",     { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "droiddeck",   { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "micewine",    { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "horizon",     { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "darkos",      { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { ".exe",        { PROFILE_PC_DXVK,        0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },

    /* PlayStation 4 Emulators (Safe validation + synchronous timeline semaphore ordering) */
    { "shadps4",     { PROFILE_PS4_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "bachata",     { PROFILE_PS4_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "onrps4",      { PROFILE_PS4_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "kiteps4",     { PROFILE_PS4_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },

    /* PlayStation 3 Emulators (Strict FP32 RSX precision + background submit thread) */
    { "armsx3",      { PROFILE_PS3_RSX,        0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },
    { "rpcs3",       { PROFILE_PS3_RSX,        0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },
    { "aps3e",       { PROFILE_PS3_RSX,        0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },

    /* PlayStation 2 Emulators (Strict FP32 GS Z-buffer precision + background submit thread) */
    { "armsx2",      { PROFILE_PS2_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "aethersx2",   { PROFILE_PS2_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "nethersx2",   { PROFILE_PS2_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "pcsx2",       { PROFILE_PS2_EMU,        0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },

    /* Nintendo Switch & Switch 2 Emulators (Turnip-Grade FP32 + noafbc + sync submit + safe validation) */
    { "eden",        { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "yuzu",        { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "sudachi",     { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "citron",      { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "uzuy",        { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "nyushu",      { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "skyline",     { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "strato",      { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "hokkaido",    { PROFILE_SWITCH_EMU,     0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },

    /* PS1, Vita, Xbox, Wii U, GameCube, Wii, 3DS, DS, N64, Sega & Retro */
    { "duckstation", { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "vita3k",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "mucore",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "hakux",       { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "xanite",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "xendroid",    { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "cemu",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "dolphin",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "citra",       { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "lime3ds",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "azahar",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "melonds",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "drastic",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "ppsspp",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "mupen64",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "flycast",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "yaba",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "retroarch",   { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "lemuroid",    { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } }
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

/* Parse manual Turnip-style G99_MODE override: 0 = auto, 1 = compat, 2 = speed, 3 = extreme */
static inline int g99_get_manual_mode(void) {
    const char *mode = getenv("G99_MODE");
    if (mode == NULL || mode[0] == '\0') {
        return 0;
    }
    if (strcasecmp(mode, "compat") == 0 || strcasecmp(mode, "safe") == 0) {
        return 1;
    }
    if (strcasecmp(mode, "speed") == 0 || strcasecmp(mode, "fast") == 0) {
        return 2;
    }
    if (strcasecmp(mode, "extreme") == 0 || strcasecmp(mode, "rtx") == 0) {
        return 3;
    }
    return 0;
}

static inline G99DeviceProfile g99_detect_profile_with_vk(const char *vk_app_name, const char *vk_engine_name) {
    static int is_cached = 0;
    static G99DeviceProfile cached_profile = {
        PROFILE_UNIVERSAL_SAFE, 0x13B5, 0x9090, "ARM Mali-G57 MC2 (G99 Universal)", 1, 1, 1, 1
    };

    if (__atomic_load_n(&is_cached, __ATOMIC_ACQUIRE)) {
        return cached_profile;
    }

    G99DeviceProfile resolved = cached_profile;
    char combined[1024] = {0};
    size_t out_idx = 0;
    int manual_mode = g99_get_manual_mode();

    if (manual_mode == 1) {
        G99DeviceProfile compat_p = { PROFILE_SWITCH_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (G99 Compat FP32)", 0, 1, 0, 0 };
        resolved = compat_p;
        goto finalize_profile;
    }
    if (manual_mode == 2) {
        G99DeviceProfile speed_p = { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (G99 Speed FP16)", 1, 1, 1, 1 };
        resolved = speed_p;
        goto finalize_profile;
    }
    if (manual_mode == 3) {
        G99DeviceProfile extreme_p = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1, 1 };
        resolved = extreme_p;
        goto finalize_profile;
    }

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
        G99DeviceProfile pc = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1, 1 };
        resolved = pc;
        goto finalize_profile;
    }

    if (strstr(combined, "shadps4") || strstr(combined, "bachata")) {
        G99DeviceProfile ps4 = { PROFILE_PS4_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)", 1, 1, 0, 0 };
        resolved = ps4;
        goto finalize_profile;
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
            resolved = G99_PROFILE_TABLE[i].profile;
            break;
        }
    }

finalize_profile:
    if (resolved.no_error) {
        setenv("MESA_NO_ERROR", "1", 0);
    }
    if (resolved.submit_thread) {
        setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
    }
    if (resolved.type == PROFILE_PC_DXVK) {
        setenv("MESA_VK_WSI_PRESENT_MODE", "mailbox", 0);
    }
    cached_profile = resolved;
    __atomic_store_n(&is_cached, 1, __ATOMIC_RELEASE);
    return cached_profile;
}

static inline G99DeviceProfile g99_detect_profile(void) {
    return g99_detect_profile_with_vk(NULL, NULL);
}

/* Automatic Driver Constructor: Smart 4G FOZ vs 1G ZSTD cache, HyperOS auto-cache path & Turnip-grade Switch/PC guards */
__attribute__((constructor))
static void g99_driver_bootstrap(void) {
    /* Unlock full Vulkan 1.3 & 1.4 features on Mali-G57 Valhall */
    setenv("PAN_I_WANT_A_BROKEN_VULKAN_DRIVER", "1", 0);

    /* Skip redundant NIR shader IR validation passes for faster on-the-fly shader compilation */
    setenv("NIR_DEBUG", "novalidate", 0);

    /* Always enable ZSTD-compressed disk shader cache */
    setenv("MESA_SHADER_CACHE_DISABLE", "false", 1);
    setenv("MESA_GLSL_CACHE_DISABLE", "false", 1);

    /* Zero-Overhead Debug Silencing */
    setenv("VK_LOADER_DEBUG", "none", 0);
    setenv("MESA_EXTENSION_MAX_YEAR", "2026", 0);

    /* Resolve writable Android app cache path if emulator didn't already set MESA_SHADER_CACHE_DIR / XDG_CACHE_HOME */
    if (getenv("MESA_SHADER_CACHE_DIR") == NULL && getenv("XDG_CACHE_HOME") == NULL) {
        char raw_cmd[256] = {0};
        FILE *cf = fopen("/proc/self/cmdline", "rb");
        if (cf) {
            size_t cn = fread(raw_cmd, 1, sizeof(raw_cmd) - 1, cf);
            fclose(cf);
            if (cn > 0 && raw_cmd[0] != '\0') {
                char base_pkg[192] = {0};
                size_t bi = 0;
                for (size_t j = 0; j < cn && raw_cmd[j] != '\0' && raw_cmd[j] != ':' && bi < sizeof(base_pkg) - 1; j++) {
                    base_pkg[bi++] = raw_cmd[j];
                }
                base_pkg[bi] = '\0';
                if (strchr(base_pkg, '.') != NULL && strchr(base_pkg, '/') == NULL && strchr(base_pkg, '\\') == NULL) {
                    unsigned int android_user = (unsigned int)(getuid() / 100000);
                    char cache_dir[320] = {0};
                    snprintf(cache_dir, sizeof(cache_dir), "/data/user/%u/%s/cache", android_user, base_pkg);
                    mkdir(cache_dir, 0700);
                    if (access(cache_dir, W_OK) == 0) {
                        setenv("MESA_SHADER_CACHE_DIR", cache_dir, 0);
                    }
                }
            }
        }
    }

    int manual_mode = g99_get_manual_mode();
    if (manual_mode == 1) {
        /* G99_MODE=compat: Strict FP32 + noafbc + native fifo + lightweight 1G ZSTD cache */
        setenv("PAN_MESA_DEBUG", "noafbc", 0);
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "1G", 0);
        g99_detect_profile();
        return;
    }
    if (manual_mode == 2 || manual_mode == 3) {
        /* G99_MODE=speed / extreme: Full AFBC + 4G FOZ ZSTD database + mailbox WSI + background submit thread */
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_DISK_CACHE_DATABASE", "1", 0);
        setenv("MESA_VK_WSI_PRESENT_MODE", "mailbox", 0);
        setenv("MESA_NO_ERROR", "1", 0);
        setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
        g99_detect_profile();
        return;
    }

    /* Automatic per-system configuration parsed before Mesa opens the Mali-G57 device */
    G99DeviceProfile prof = g99_detect_profile();

    if (prof.type == PROFILE_PC_DXVK) {
        /* PC & Native Ports: 4G FOZ indexed database + mailbox WSI for rapid DXVK/VKD3D streaming */
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_DISK_CACHE_DATABASE", "1", 0);
        setenv("MESA_VK_WSI_PRESENT_MODE", "mailbox", 0);
    } else {
        /* Console Emulators (Switch/PS4/PS3/PS2/Retro): Lightweight 1G single-file ZSTD cache prevents UFS 2.2 double-write stutter */
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "1G", 0);
    }

    if (prof.type == PROFILE_SWITCH_EMU || prof.type == PROFILE_PS2_EMU || prof.type == PROFILE_PS3_RSX) {
        setenv("PAN_MESA_DEBUG", "noafbc", 0);
    }
    if (prof.no_error) {
        setenv("MESA_NO_ERROR", "1", 0);
    }
    if (prof.submit_thread) {
        setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* G99_AUTO_PROFILE_H */
