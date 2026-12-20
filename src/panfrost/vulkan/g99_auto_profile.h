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
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PROFILE_UNIVERSAL_SAFE = 0,
    PROFILE_NATIVE_PORT,
    PROFILE_PC_DXVK,
    PROFILE_PS4_EMU,
    PROFILE_SWITCH_EMU,
    PROFILE_XBOX360_XENOS,
    PROFILE_PS3_RSX,
    PROFILE_PS2_EMU,
    PROFILE_VITA_XBOX_RETRO
} G99ProfileType;

typedef struct {
    G99ProfileType type;
    uint32_t vendor_id;
    uint32_t device_id;
    const char *device_name;
    uint8_t force_fp16;
    uint8_t relaxed_sync;
    uint8_t no_error;
    uint8_t submit_thread;
} G99DeviceProfile;

typedef struct {
    const char *keyword;
    G99DeviceProfile profile;
} G99LookupEntry;

static const G99LookupEntry G99_PROFILE_TABLE[] = {
    /* Native Android Ports (Low-latency direct submit + fifo WSI for snappy camera + RTX 3060 spoof) */
    { "nstrainer",   { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "fuzzy",       { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "gtav",        { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "gta5",        { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "playgtav",    { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "xhyn",        { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },

    /* PC Emulators (RTX 3060 spoof + FP16 + 4G FOZ + low-latency fifo swapchain) */
    { "winlator",    { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "ludashi",     { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "mobox",       { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "gamehub",     { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "gamenative",  { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "bannerlator", { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "panplay",     { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "droiddeck",   { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "micewine",    { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "horizon",     { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "darkos",      { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { ".exe",        { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },

    /* PlayStation 4 Emulators (Safe validation + synchronous timeline semaphore ordering) */
    { "shadps4",     { PROFILE_PS4_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "bachata",     { PROFILE_PS4_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "onrps4",      { PROFILE_PS4_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "kiteps4",     { PROFILE_PS4_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },

    /* Xbox 360 Emulators & Ports (Strict FP32 Xenos precision + noafbc EDRAM guard) */
    { "xenia",       { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "ax360e",      { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "xbox360",     { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "pes2018",     { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "pes18",       { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "xanite",      { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "xendroid",    { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },

    /* PlayStation 3 Emulators (Strict FP32 RSX precision + background submit thread) */
    { "armsx3",      { PROFILE_PS3_RSX,         0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },
    { "rpcs3",       { PROFILE_PS3_RSX,         0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },
    { "aps3e",       { PROFILE_PS3_RSX,         0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },

    /* PlayStation 2 Emulators (Strict FP32 GS Z-buffer precision + background submit thread) */
    { "armsx2",      { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "aethersx2",   { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "nethersx2",   { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "pcsx2",       { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },

    /* Nintendo Switch & Switch 2 Emulators (Turnip-Grade FP32 + noafbc + sync submit + safe validation) */
    { "eden",        { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "yuzu",        { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "sudachi",     { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "citron",      { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "uzuy",        { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "nyushu",      { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "skyline",     { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "strato",      { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "hokkaido",    { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },

    /* Original Xbox, PS1, Vita, Wii U, GameCube, Wii, 3DS, DS, N64, Sega & Retro */
    { "xemu",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "cxbx",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "xbx",         { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "duckstation", { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "vita3k",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "mucore",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "hakux",       { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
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

static int g99_crash_recovered = 0;
static int g99_log_written = 0;
static char g99_app_cache_dir[320] = {0};
static char g99_session_lock_path[352] = {0};

/* Pin background shader compiler workers to efficiency cores (0-5) so Cortex-A76 (6-7) stay cool & stutter-free */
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

/* Parse manual Turnip-style G99_MODE / G99_BATTERY override: 0 = auto, 1 = compat, 2 = speed, 3 = extreme, 4 = cool */
static inline int g99_get_manual_mode(void) {
    const char *batt = getenv("G99_BATTERY");
    if (batt != NULL && batt[0] == '1') {
        return 4;
    }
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
    if (strcasecmp(mode, "cool") == 0 || strcasecmp(mode, "battery") == 0) {
        return 4;
    }
    return 0;
}

/* Optional zero-overhead diagnostic log (active ONLY when G99_LOG=1 is explicitly set) */
static inline void g99_write_diagnostic_log(const G99DeviceProfile *prof, int manual_mode, int crash_rec) {
    const char *log_env = getenv("G99_LOG");
    if (log_env == NULL || log_env[0] != '1') {
        return;
    }
    if (__atomic_exchange_n(&g99_log_written, 1, __ATOMIC_ACQ_REL) != 0) {
        return;
    }
    const char *target_dir = NULL;
    if (g99_app_cache_dir[0] != '\0') {
        target_dir = g99_app_cache_dir;
    } else if (getenv("MESA_SHADER_CACHE_DIR") != NULL) {
        target_dir = getenv("MESA_SHADER_CACHE_DIR");
    } else if (getenv("TMPDIR") != NULL) {
        target_dir = getenv("TMPDIR");
    } else {
        target_dir = "/data/local/tmp";
    }
    char log_path[384] = {0};
    snprintf(log_path, sizeof(log_path), "%s/g99_driver.log", target_dir);
    FILE *lf = fopen(log_path, "w");
    if (lf) {
        const char *pan_dbg = getenv("PAN_MESA_DEBUG");
        const char *db_env = getenv("MESA_DISK_CACHE_DATABASE");
        const char *sf_env = getenv("MESA_DISK_CACHE_SINGLE_FILE");
        fprintf(lf,
                "G99 Ultra Universal PanVK v13 Diagnostic\n"
                "Device Name    : %s\n"
                "Vendor/Device  : 0x%04X / 0x%04X\n"
                "Profile ID     : %d (manual_mode=%d, crash_recovered=%d)\n"
                "Shader Math    : %s\n"
                "AFBC State     : %s\n"
                "Submit Thread  : %s\n"
                "Cache Backend  : %s\n"
                "Cache Dir      : %s\n",
                prof->device_name,
                prof->vendor_id, prof->device_id,
                (int)prof->type, manual_mode, crash_rec,
                prof->force_fp16 ? "FP16 Fast" : "FP32 Strict",
                (pan_dbg && strstr(pan_dbg, "noafbc")) ? "Disabled (noafbc)" : "Enabled (Full AFBC)",
                prof->submit_thread ? "Async Background" : "Low-Latency Direct",
                (db_env && db_env[0] == '1') ? "4G FOZ ZSTD Database" :
                ((sf_env && sf_env[0] == '1') ? "1G Single-File ZSTD" : "Standard ZSTD"),
                target_dir);
        fclose(lf);
    }
}

static inline G99DeviceProfile g99_detect_profile_with_vk(const char *vk_app_name, const char *vk_engine_name) {
    static int is_cached = 0;
    static G99DeviceProfile cached_profile = {
        PROFILE_UNIVERSAL_SAFE, 0x13B5, 0x9090, "ARM Mali-G57 MC2 (G99 Universal)", 1, 1, 1, 0
    };

    if (__builtin_expect(!!(__atomic_load_n(&is_cached, __ATOMIC_ACQUIRE)), 1)) {
        return cached_profile;
    }

    G99DeviceProfile resolved = cached_profile;
    char cmd_buf[512] = {0};
    char vk_buf[512] = {0};
    size_t out_idx = 0;
    int manual_mode = g99_get_manual_mode();
    int crash_rec = __atomic_load_n(&g99_crash_recovered, __ATOMIC_ACQUIRE);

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
    if (manual_mode == 4) {
        G99DeviceProfile cool_p = { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (G99 Cool/Battery)", 1, 1, 1, 0 };
        resolved = cool_p;
        goto finalize_profile;
    }
    if (crash_rec) {
        G99DeviceProfile rec_p = { PROFILE_SWITCH_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (G99 Safe Recovery)", 0, 1, 0, 0 };
        resolved = rec_p;
        goto finalize_profile;
    }

    /* Priority 1: Scan /proc/self/cmdline first so native ports (Fuzzy GTA 5) lock onto low-latency direct submit */
    char raw_cmdline[1024] = {0};
    FILE *f = fopen("/proc/self/cmdline", "rb");
    if (f) {
        size_t n = fread(raw_cmdline, 1, sizeof(raw_cmdline) - 1, f);
        fclose(f);
        size_t pos = 0;
        while (pos < n && out_idx < sizeof(cmd_buf) - 2) {
            const char *arg = &raw_cmdline[pos];
            size_t arg_len = strlen(arg);
            if (arg_len > 0) {
                const char *base = arg;
                for (size_t k = 0; k < arg_len; k++) {
                    if (arg[k] == '/' || arg[k] == '\\') {
                        base = &arg[k + 1];
                    }
                }
                while (*base && out_idx < sizeof(cmd_buf) - 2) {
                    cmd_buf[out_idx++] = (char)tolower((unsigned char)*base++);
                }
                cmd_buf[out_idx++] = ' ';
            }
            pos += arg_len + 1;
        }
    }
    cmd_buf[out_idx] = '\0';

    size_t table_count = sizeof(G99_PROFILE_TABLE) / sizeof(G99_PROFILE_TABLE[0]);
    for (size_t i = 0; i < table_count; i++) {
        if (strstr(cmd_buf, G99_PROFILE_TABLE[i].keyword) != NULL) {
            resolved = G99_PROFILE_TABLE[i].profile;
            goto finalize_profile;
        }
    }

    /* Priority 2: Fallback to VkApplicationInfo engine/app name if cmdline had no direct match */
    out_idx = 0;
    const char *vk_inputs[2] = { vk_engine_name, vk_app_name };
    for (int v = 0; v < 2; v++) {
        if (vk_inputs[v] != NULL) {
            const char *src = vk_inputs[v];
            while (*src && out_idx < sizeof(vk_buf) - 2) {
                vk_buf[out_idx++] = (char)tolower((unsigned char)*src++);
            }
            vk_buf[out_idx++] = ' ';
        }
    }
    vk_buf[out_idx] = '\0';

    if (strstr(vk_buf, "dxvk") || strstr(vk_buf, "vkd3d") ||
        strstr(vk_buf, "zink") || strstr(vk_buf, "wine")) {
        G99DeviceProfile pc = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1, 1 };
        resolved = pc;
        goto finalize_profile;
    }

    if (strstr(vk_buf, "shadps4") || strstr(vk_buf, "bachata")) {
        G99DeviceProfile ps4 = { PROFILE_PS4_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)", 1, 1, 0, 0 };
        resolved = ps4;
        goto finalize_profile;
    }

    for (size_t i = 0; i < table_count; i++) {
        if (strstr(vk_buf, G99_PROFILE_TABLE[i].keyword) != NULL) {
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
    g99_write_diagnostic_log(&resolved, manual_mode, crash_rec);
    cached_profile = resolved;
    __atomic_store_n(&is_cached, 1, __ATOMIC_RELEASE);
    return cached_profile;
}

static inline G99DeviceProfile g99_detect_profile(void) {
    return g99_detect_profile_with_vk(NULL, NULL);
}

/* Automatic Driver Constructor: Low-latency camera fifo WSI, Game-Turbo priority, RAM table lock & Crash Guard */
__attribute__((constructor))
static void g99_driver_bootstrap(void) {
    /* Game-Turbo Replacement: Boost render thread priority safely & pin lookup table in physical LPDDR4X RAM */
    (void)setpriority(PRIO_PROCESS, 0, -4);
    (void)mlock(G99_PROFILE_TABLE, sizeof(G99_PROFILE_TABLE));

    /* Unlock full Vulkan 1.3 & 1.4 features on Mali-G57 Valhall */
    setenv("PAN_I_WANT_A_BROKEN_VULKAN_DRIVER", "1", 0);

    /* Skip redundant NIR shader IR validation passes for faster on-the-fly shader compilation */
    setenv("NIR_DEBUG", "novalidate", 0);

    /* Low-Latency Android SurfaceFlinger WSI (Eliminates 2-3 frame camera drag/input lag on touch controls) */
    setenv("MESA_VK_WSI_PRESENT_MODE", "fifo", 0);

    /* Always enable ZSTD-compressed disk shader cache */
    setenv("MESA_SHADER_CACHE_DISABLE", "false", 1);
    setenv("MESA_GLSL_CACHE_DISABLE", "false", 1);

    /* Zero-Overhead Debug Silencing */
    setenv("VK_LOADER_DEBUG", "none", 0);
    setenv("MESA_EXTENSION_MAX_YEAR", "2026", 0);

    /* Resolve HyperOS writable app cache directory for MESA_SHADER_CACHE_DIR, Crash Guard & G99_LOG */
    char raw_cmd[256] = {0};
    FILE *cf = fopen("/proc/self/cmdline", "rb");
    if (cf) {
        size_t cn = fread(raw_cmd, 1, sizeof(raw_cmd) - 1, cf);
        fclose(cf);
        if (cn > 0 && raw_cmd[0] != '\0') {
            int is_subprocess = (strchr(raw_cmd, ':') != NULL);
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
                    snprintf(g99_app_cache_dir, sizeof(g99_app_cache_dir), "%s", cache_dir);
                    if (getenv("MESA_SHADER_CACHE_DIR") == NULL && getenv("XDG_CACHE_HOME") == NULL) {
                        setenv("MESA_SHADER_CACHE_DIR", cache_dir, 0);
                    }
                    if (!is_subprocess) {
                        snprintf(g99_session_lock_path, sizeof(g99_session_lock_path), "%s/g99_session.lock", cache_dir);
                        if (access(g99_session_lock_path, F_OK) == 0) {
                            /* Previous main session crashed: trigger single-session safe compat recovery */
                            unlink(g99_session_lock_path);
                            __atomic_store_n(&g99_crash_recovered, 1, __ATOMIC_RELEASE);
                        } else {
                            int lfd = open(g99_session_lock_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
                            if (lfd >= 0) {
                                close(lfd);
                            }
                        }
                    }
                }
            }
        }
    }

    int manual_mode = g99_get_manual_mode();
    if (manual_mode == 1) {
        /* G99_MODE=compat: Strict FP32 + noafbc + native fifo + 1G Single-File ZSTD cache */
        setenv("PAN_MESA_DEBUG", "noafbc", 0);
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_DISK_CACHE_SINGLE_FILE", "1", 0);
        g99_detect_profile();
        return;
    }
    if (manual_mode == 2 || manual_mode == 3) {
        /* G99_MODE=speed / extreme: Full AFBC + 4G FOZ ZSTD database + background submit thread */
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_DISK_CACHE_DATABASE", "1", 0);
        setenv("MESA_NO_ERROR", "1", 0);
        setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
        g99_detect_profile();
        return;
    }
    if (manual_mode == 4) {
        /* G99_MODE=cool / G99_BATTERY=1: FP16 + full AFBC + native fifo VSync rest + 1G Single-File ZSTD cache */
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_DISK_CACHE_SINGLE_FILE", "1", 0);
        setenv("MESA_NO_ERROR", "1", 0);
        g99_detect_profile();
        return;
    }
    if (__atomic_load_n(&g99_crash_recovered, __ATOMIC_ACQUIRE)) {
        /* Single-session crash recovery: FP32 + noafbc + native fifo + 1G Single-File ZSTD cache */
        setenv("PAN_MESA_DEBUG", "noafbc", 0);
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_DISK_CACHE_SINGLE_FILE", "1", 0);
        g99_detect_profile();
        return;
    }

    /* Automatic per-system configuration parsed before Mesa opens the Mali-G57 device */
    G99DeviceProfile prof = g99_detect_profile();

    if (prof.type == PROFILE_NATIVE_PORT || prof.type == PROFILE_PC_DXVK) {
        /* Native Ports & PC Emulators: 4G FOZ indexed database for rapid open-world shader streaming */
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_DISK_CACHE_DATABASE", "1", 0);
    } else {
        /* Console Emulators (Switch/X360/PS4/PS3/PS2/Retro): 1G Single-File ZSTD cache prevents UFS 2.2 stutter */
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_DISK_CACHE_SINGLE_FILE", "1", 0);
    }

    if (prof.type == PROFILE_SWITCH_EMU || prof.type == PROFILE_XBOX360_XENOS ||
        prof.type == PROFILE_PS2_EMU || prof.type == PROFILE_PS3_RSX) {
        setenv("PAN_MESA_DEBUG", "noafbc", 0);
    }
    if (prof.no_error) {
        setenv("MESA_NO_ERROR", "1", 0);
    }
    if (prof.submit_thread) {
        setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
    }
}

/* Clean exit destructor removes main-process crash marker */
__attribute__((destructor))
static void g99_driver_shutdown(void) {
    if (g99_session_lock_path[0] != '\0') {
        unlink(g99_session_lock_path);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* G99_AUTO_PROFILE_H */
