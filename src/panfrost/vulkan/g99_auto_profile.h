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
#include <time.h>
#include <dirent.h>
#include <signal.h>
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
    PROFILE_PC_VKD3D,
    PROFILE_PS4_EMU,
    PROFILE_SWITCH_EMU,
    PROFILE_SWITCH_NCE_HYBRID,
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

typedef struct __attribute__((packed)) {
    uint32_t magic;
    uint8_t crashes;
    uint8_t stutters;
    uint8_t clean_runs;
    uint8_t active;
    uint8_t tier;
    uint8_t cache_snap;
    uint32_t start_sec;
} G99AdaptiveMem;

#define G99_MEM_MAGIC 0x4739394DU

static const G99LookupEntry G99_PROFILE_TABLE[] = {
    { "nstrainer",   { PROFILE_NATIVE_PORT,       0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 0 } },
    { "fuzzy",       { PROFILE_NATIVE_PORT,       0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 0 } },
    { "gtav",        { PROFILE_NATIVE_PORT,       0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 0 } },
    { "gta5",        { PROFILE_NATIVE_PORT,       0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 0 } },
    { "playgtav",    { PROFILE_NATIVE_PORT,       0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 0 } },
    { "xhyn",        { PROFILE_NATIVE_PORT,       0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 0 } },
    { "winlator",    { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "ludashi",     { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "mobox",       { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "gamehub",     { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "gamenative",  { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "bannerlator", { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "panplay",     { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "droiddeck",   { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "micewine",    { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "horizon",     { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "darkos",      { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "termux",      { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "pluvia",      { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "exagear",     { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "box64",       { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "fex",         { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { ".exe",        { PROFILE_PC_DXVK,           0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",         1, 1, 1, 1 } },
    { "shadps4",     { PROFILE_PS4_EMU,           0x13B5, 0x9090, "Mali-G57 (PS4 GCN Tuned)",        1, 1, 0, 0 } },
    { "bachata",     { PROFILE_PS4_EMU,           0x13B5, 0x9090, "Mali-G57 (PS4 GCN Tuned)",        1, 1, 0, 0 } },
    { "onrps4",      { PROFILE_PS4_EMU,           0x13B5, 0x9090, "Mali-G57 (PS4 GCN Tuned)",        1, 1, 0, 0 } },
    { "kiteps4",     { PROFILE_PS4_EMU,           0x13B5, 0x9090, "Mali-G57 (PS4 GCN Tuned)",        1, 1, 0, 0 } },
    { "fpps4",       { PROFILE_PS4_EMU,           0x13B5, 0x9090, "Mali-G57 (PS4 GCN Tuned)",        1, 1, 0, 0 } },
    { "kyty",        { PROFILE_PS4_EMU,           0x13B5, 0x9090, "Mali-G57 (PS4 GCN Tuned)",        1, 1, 0, 0 } },
    { "xenia",       { PROFILE_XBOX360_XENOS,     0x13B5, 0x9090, "Mali-G57 (X360 Xenos FP32)",      0, 1, 1, 1 } },
    { "ax360e",      { PROFILE_XBOX360_XENOS,     0x13B5, 0x9090, "Mali-G57 (X360 Xenos FP32)",      0, 1, 1, 1 } },
    { "xbox360",     { PROFILE_XBOX360_XENOS,     0x13B5, 0x9090, "Mali-G57 (X360 Xenos FP32)",      0, 1, 1, 1 } },
    { "pes2018",     { PROFILE_XBOX360_XENOS,     0x13B5, 0x9090, "Mali-G57 (X360 Xenos FP32)",      0, 1, 1, 1 } },
    { "pes18",       { PROFILE_XBOX360_XENOS,     0x13B5, 0x9090, "Mali-G57 (X360 Xenos FP32)",      0, 1, 1, 1 } },
    { "xanite",      { PROFILE_XBOX360_XENOS,     0x13B5, 0x9090, "Mali-G57 (X360 Xenos FP32)",      0, 1, 1, 1 } },
    { "xendroid",    { PROFILE_XBOX360_XENOS,     0x13B5, 0x9090, "Mali-G57 (X360 Xenos FP32)",      0, 1, 1, 1 } },
    { "armsx3",      { PROFILE_PS3_RSX,           0x13B5, 0x9090, "Mali-G57 (PS3 RSX FP32)",         0, 1, 1, 1 } },
    { "rpcs3",       { PROFILE_PS3_RSX,           0x13B5, 0x9090, "Mali-G57 (PS3 RSX FP32)",         0, 1, 1, 1 } },
    { "aps3e",       { PROFILE_PS3_RSX,           0x13B5, 0x9090, "Mali-G57 (PS3 RSX FP32)",         0, 1, 1, 1 } },
    { "armsx2",      { PROFILE_PS2_EMU,           0x13B5, 0x9090, "Mali-G57 (PS2 GS FP32)",          0, 1, 1, 1 } },
    { "aethersx2",   { PROFILE_PS2_EMU,           0x13B5, 0x9090, "Mali-G57 (PS2 GS FP32)",          0, 1, 1, 1 } },
    { "nethersx2",   { PROFILE_PS2_EMU,           0x13B5, 0x9090, "Mali-G57 (PS2 GS FP32)",          0, 1, 1, 1 } },
    { "pcsx2",       { PROFILE_PS2_EMU,           0x13B5, 0x9090, "Mali-G57 (PS2 GS FP32)",          0, 1, 1, 1 } },
    { "damonps2",    { PROFILE_PS2_EMU,           0x13B5, 0x9090, "Mali-G57 (PS2 GS FP32)",          0, 1, 1, 1 } },
    { "play!",       { PROFILE_PS2_EMU,           0x13B5, 0x9090, "Mali-G57 (PS2 GS FP32)",          0, 1, 1, 1 } },
    { "peanut",      { PROFILE_SWITCH_NCE_HYBRID, 0x13B5, 0x9090, "Mali-G57 (Switch NCE Hybrid)",    0, 1, 1, 0 } },
    { "cherry",      { PROFILE_SWITCH_NCE_HYBRID, 0x13B5, 0x9090, "Mali-G57 (Switch NCE Hybrid)",    0, 1, 1, 0 } },
    { "eden",        { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "yuzu",        { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "sudachi",     { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "citron",      { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "uzuy",        { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "nyushu",      { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "skyline",     { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "strato",      { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "hokkaido",    { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "kenji",       { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "ryujinx",     { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "eggns",       { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "suyu",        { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "torzu",       { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "ziunx",       { PROFILE_SWITCH_EMU,        0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)",   0, 1, 0, 0 } },
    { "xemu",        { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "cxbx",        { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "xbx",         { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "duckstation", { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "epsxe",       { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "vita3k",      { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "mucore",      { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "hakux",       { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "cemu",        { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "dolphin",     { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "mmjr",        { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "citra",       { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "lime3ds",     { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "azahar",      { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "borked3ds",   { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "mandarine",   { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "melonds",     { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "drastic",     { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "ppsspp",      { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "mupen64",     { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "flycast",     { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "redream",     { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "yaba",        { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "kronos",      { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "retroarch",   { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } },
    { "lemuroid",    { PROFILE_VITA_XBOX_RETRO,   0x13B5, 0x9090, "Mali-G57 (Retro Fast FP16)",      1, 1, 1, 1 } }
};

static int g99_ai_stage = 0;
static int g99_thermal_guard = 0;
static int g99_bat_temp_decideg = 0;
static int g99_soc_temp_millideg = 0;
static int g99_gpu_cores = 2;
static int g99_cpu_total = 8;
static int g99_resume_prio = -2;
static size_t g99_prefetched_bytes = 0;
static int g99_log_written = 0;
static char g99_app_cache_dir[320] = {0};
static char g99_mem_file_path[360] = {0};
static char g99_resolved_name[64] = {0};

static inline void g99_detect_silicon(void) {
    FILE *mf = fopen("/sys/class/misc/mali0/device/core_mask", "r");
    if (mf) {
        char mbuf[32] = {0};
        if (fgets(mbuf, sizeof(mbuf), mf) != NULL) {
            unsigned long long mask = strtoull(mbuf, NULL, 0);
            int cores = __builtin_popcountll(mask);
            if (cores >= 1 && cores <= 16) g99_gpu_cores = cores;
        }
        fclose(mf);
    }
    FILE *cf = fopen("/sys/devices/system/cpu/present", "r");
    if (cf) {
        int lo = 0, hi = 7;
        if (fscanf(cf, "%d-%d", &lo, &hi) == 2 && hi >= 1 && hi < 32) g99_cpu_total = hi + 1;
        fclose(cf);
    }
}

static inline void g99_pin_compiler_thread(void) {
#if defined(__linux__) && defined(CPU_SET)
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    int eff = (g99_cpu_total > 2) ? (g99_cpu_total - 2) : g99_cpu_total;
    for (int c = 0; c < eff && c < CPU_SETSIZE; c++) CPU_SET(c, &cpuset);
    sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
#endif
}

static inline void g99_restore_all_cores(void) {
#if defined(__linux__) && defined(CPU_SET)
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    for (int c = 0; c < g99_cpu_total && c < CPU_SETSIZE; c++) CPU_SET(c, &cpuset);
    sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
#endif
}

static void g99_resume_handler(int sig) {
    (void)sig;
    int saved_errno = errno;
    (void)setpriority(PRIO_PROCESS, 0, g99_resume_prio);
    g99_restore_all_cores();
    errno = saved_errno;
}

static inline int g99_read_sysfs_int(const char *path, int fallback) {
    FILE *f = fopen(path, "r");
    if (!f) return fallback;
    int val = fallback;
    if (fscanf(f, "%d", &val) != 1) val = fallback;
    fclose(f);
    return val;
}

static inline int g99_check_thermal_battery(void) {
    int cap = g99_read_sysfs_int("/sys/class/power_supply/battery/capacity", 100);
    int temp = g99_read_sysfs_int("/sys/class/power_supply/battery/temp", 320);
    int max_soc = 45000;
    for (int z = 0; z <= 4; z++) {
        char zpath[64];
        snprintf(zpath, sizeof(zpath), "/sys/class/thermal/thermal_zone%d/temp", z);
        int zt = g99_read_sysfs_int(zpath, -1);
        if (zt > 0 && zt < 120000 && zt > max_soc) max_soc = zt;
    }
    g99_bat_temp_decideg = temp;
    g99_soc_temp_millideg = max_soc;
    int discharging = 1;
    FILE *sf = fopen("/sys/class/power_supply/battery/status", "r");
    if (sf) {
        char st[32] = {0};
        if (fgets(st, sizeof(st), sf) != NULL && strncasecmp(st, "Discharging", 11) != 0) discharging = 0;
        fclose(sf);
    }
    return (temp >= 410 || max_soc >= 68000 || (discharging && cap <= 20)) ? 1 : 0;
}

static inline size_t g99_measure_cache_bytes(const char *cache_dir) {
    if (!cache_dir || !cache_dir[0]) return 0;
    DIR *d = opendir(cache_dir);
    if (!d) return 0;
    size_t total = 0;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (ent->d_name[0] == '.' || strstr(ent->d_name, ".bak")) continue;
        if (strstr(ent->d_name, ".foz") || strstr(ent->d_name, "mesa_shader") || strstr(ent->d_name, ".bin")) {
            char fp[512];
            snprintf(fp, sizeof(fp), "%s/%s", cache_dir, ent->d_name);
            struct stat st;
            if (stat(fp, &st) == 0 && S_ISREG(st.st_mode) && st.st_size > 0) total += (size_t)st.st_size;
        }
    }
    closedir(d);
    return total;
}

static inline size_t g99_prewarm_one_file(const char *fpath, size_t rem) {
    if (rem == 0) return 0;
    int pfd = open(fpath, O_RDONLY);
    if (pfd < 0) return 0;
    size_t done = 0;
    struct stat st;
    if (fstat(pfd, &st) == 0 && S_ISREG(st.st_mode) && st.st_size > 0) {
        done = (size_t)st.st_size;
        if (done > rem) done = rem;
#if defined(POSIX_FADV_SEQUENTIAL) && defined(POSIX_FADV_WILLNEED)
        (void)posix_fadvise(pfd, 0, (off_t)done, POSIX_FADV_SEQUENTIAL);
        (void)posix_fadvise(pfd, 0, (off_t)done, POSIX_FADV_WILLNEED);
#endif
    }
    close(pfd);
    return done;
}

static inline size_t g99_prewarm_shader_cache(const char *cache_dir, int full_warm) {
    if (!cache_dir || !cache_dir[0]) return 0;
    uint64_t avail_kb = 0;
    FILE *mf = fopen("/proc/meminfo", "r");
    if (mf) {
        char line[128];
        while (fgets(line, sizeof(line), mf)) {
            if (strncmp(line, "MemAvailable:", 13) == 0) { avail_kb = strtoull(line + 13, NULL, 10); break; }
        }
        fclose(mf);
    }
    if (avail_kb < 1100000ULL) return 0;
    size_t budget = (g99_gpu_cores == 1) ? (4U * 1024U * 1024U) : (8U * 1024U * 1024U);
    if (full_warm) {
        if (g99_gpu_cores == 1) budget = (avail_kb >= 1800000ULL) ? (32U * 1024U * 1024U) : (16U * 1024U * 1024U);
        else budget = (avail_kb >= 1800000ULL) ? (64U * 1024U * 1024U) : (32U * 1024U * 1024U);
    }

    size_t prefetched = 0;
    const char *priority_names[2] = { "foz_cache_idx.foz", "foz_cache.foz" };
    for (int p = 0; p < 2 && prefetched < budget; p++) {
        char ppath[512];
        snprintf(ppath, sizeof(ppath), "%s/%s", cache_dir, priority_names[p]);
        prefetched += g99_prewarm_one_file(ppath, budget - prefetched);
    }

    DIR *d = opendir(cache_dir);
    if (!d) return prefetched;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL && prefetched < budget) {
        if (ent->d_name[0] == '.' || strstr(ent->d_name, ".bak")) continue;
        if (strcmp(ent->d_name, "foz_cache_idx.foz") == 0 || strcmp(ent->d_name, "foz_cache.foz") == 0) continue;
        if (strstr(ent->d_name, ".foz") || strstr(ent->d_name, "mesa_shader") || strstr(ent->d_name, ".bin")) {
            char fpath[512];
            snprintf(fpath, sizeof(fpath), "%s/%s", cache_dir, ent->d_name);
            prefetched += g99_prewarm_one_file(fpath, budget - prefetched);
        }
    }
    closedir(d);
    return prefetched;
}

static inline int g99_is_version_token(const char *s, size_t len) {
    if (len == 0) return 1;
    size_t start = (len > 1 && (s[0] == 'v' || s[0] == 'V' || s[0] == 'r' || s[0] == 'R') && isdigit((unsigned char)s[1])) ? 1 : 0;
    int has_digit = 0;
    for (size_t k = start; k < len; k++) {
        unsigned char c = (unsigned char)s[k];
        if (isdigit(c)) has_digit = 1;
        else if (c != '.' && c != '-' && c != '_') return 0;
    }
    return has_digit;
}

static inline uint32_t g99_fnv1a_cmdline(const char *buf, size_t len) {
    uint32_t h = 2166136261U;
    size_t pos = 0;
    while (pos < len) {
        const char *arg = &buf[pos];
        size_t alen = strlen(arg);
        if (alen > 0) {
            const char *base = arg;
            for (size_t k = 0; k < alen; k++) if (arg[k] == '/' || arg[k] == '\\') base = &arg[k + 1];
            if (!g99_is_version_token(base, strlen(base))) {
                while (*base) { h ^= (uint32_t)(unsigned char)tolower((unsigned char)*base++); h *= 16777619U; }
                h ^= 0x20U; h *= 16777619U;
            }
        }
        pos += alen + 1;
    }
    return h;
}

typedef struct {
    int disabled, reset_mem, base_preset, mod_afbc, mod_fp, mod_submit, mod_rtx, mod_wsi, mod_cache, mod_fast, mod_nocrc;
} G99ModeFlags;

static inline G99ModeFlags g99_parse_mode_flags(void) {
    G99ModeFlags f;
    memset(&f, 0, sizeof(f));
    const char *batt = getenv("G99_BATTERY");
    if (batt && batt[0] == '1') f.base_preset = 4;
    const char *raw = getenv("G99_MODE");
    if (!raw || !raw[0]) return f;
    char buf[128] = {0};
    snprintf(buf, sizeof(buf), "%s", raw);
    char *saveptr = NULL, *tok = strtok_r(buf, ",; ", &saveptr);
    while (tok) {
        if (!strcasecmp(tok, "off") || !strcasecmp(tok, "disable") || !strcasecmp(tok, "stock")) f.disabled = 1;
        else if (!strcasecmp(tok, "reset")) f.reset_mem = 1;
        else if (!strcasecmp(tok, "compat") || !strcasecmp(tok, "safe")) f.base_preset = 1;
        else if (!strcasecmp(tok, "speed") || !strcasecmp(tok, "fast")) f.base_preset = 2;
        else if (!strcasecmp(tok, "extreme") || !strcasecmp(tok, "rtx")) { f.base_preset = 3; f.mod_rtx = 1; }
        else if (!strcasecmp(tok, "cool") || !strcasecmp(tok, "battery")) f.base_preset = 4;
        else if (!strcasecmp(tok, "pc")) f.base_preset = 5;
        else if (!strcasecmp(tok, "switch")) f.base_preset = 6;
        else if (!strcasecmp(tok, "ps2")) f.base_preset = 7;
        else if (!strcasecmp(tok, "ps3")) f.base_preset = 8;
        else if (!strcasecmp(tok, "ps4")) f.base_preset = 9;
        else if (!strcasecmp(tok, "noafbc")) f.mod_afbc = -1;
        else if (!strcasecmp(tok, "afbc")) f.mod_afbc = 1;
        else if (!strcasecmp(tok, "fp16")) f.mod_fp = 1;
        else if (!strcasecmp(tok, "fp32")) f.mod_fp = -1;
        else if (!strcasecmp(tok, "sync")) f.mod_submit = -1;
        else if (!strcasecmp(tok, "async")) f.mod_submit = 1;
        else if (!strcasecmp(tok, "fifo")) f.mod_wsi = 1;
        else if (!strcasecmp(tok, "mailbox")) f.mod_wsi = 2;
        else if (!strcasecmp(tok, "foz")) f.mod_cache = 1;
        else if (!strcasecmp(tok, "singlefile")) f.mod_cache = 2;
        else if (!strcasecmp(tok, "gofaster")) f.mod_fast = 1;
        else if (!strcasecmp(tok, "nocrc")) f.mod_nocrc = 1;
        tok = strtok_r(NULL, ",; ", &saveptr);
    }
    return f;
}

static inline void g99_apply_mode_modifiers(G99DeviceProfile *p, const G99ModeFlags *f) {
    if (f->mod_fp == 1) p->force_fp16 = 1;
    else if (f->mod_fp == -1) p->force_fp16 = 0;
    if (f->mod_submit == 1) p->submit_thread = 1;
    else if (f->mod_submit == -1) p->submit_thread = 0;
    if (f->mod_rtx == 1) { p->vendor_id = 0x10DE; p->device_id = 0x2504; p->device_name = "NVIDIA GeForce RTX 3060"; }
    if (p->vendor_id == 0x13B5 && strncmp(p->device_name, "Mali-G57", 8) == 0) {
        snprintf(g99_resolved_name, sizeof(g99_resolved_name), "Mali-G57 MC%d%s", g99_gpu_cores, p->device_name + 8);
        p->device_name = g99_resolved_name;
    }
}

static inline void g99_write_diagnostic_log(const G99DeviceProfile *prof, const G99ModeFlags *f, int stage, int therm) {
    const char *log_env = getenv("G99_LOG");
    if (!log_env || log_env[0] != '1') return;
    if (__atomic_exchange_n(&g99_log_written, 1, __ATOMIC_ACQ_REL) != 0) return;
    const char *dir = g99_app_cache_dir[0] ? g99_app_cache_dir : (getenv("TMPDIR") ? getenv("TMPDIR") : "/data/local/tmp");
    char path[384] = {0};
    snprintf(path, sizeof(path), "%s/g99_driver.log", dir);
    FILE *lf = fopen(path, "w");
    if (lf) {
        fprintf(lf, "G99 Ultra Universal PanVK v17 | %s (MC%d, %d-CPU) | Profile=%d Stage=%d Therm=%d (Bat=%.1fC SoC=%.1fC) | FP=%s | PAN_DEBUG=%s | Prefetch=%uMB\n",
                prof->device_name, g99_gpu_cores, g99_cpu_total, (int)prof->type, stage, therm,
                (double)g99_bat_temp_decideg / 10.0, (double)g99_soc_temp_millideg / 1000.0,
                prof->force_fp16 ? "FP16" : "FP32", getenv("PAN_MESA_DEBUG") ? getenv("PAN_MESA_DEBUG") : "default",
                (unsigned int)(g99_prefetched_bytes / (1024U * 1024U)));
        fclose(lf);
    }
}

static inline G99DeviceProfile g99_detect_profile_with_vk(const char *vk_app_name, const char *vk_engine_name) {
    static int is_cached = 0;
    static G99DeviceProfile cached_profile = { PROFILE_UNIVERSAL_SAFE, 0x13B5, 0x9090, "Mali-G57 (G99 Universal)", 1, 1, 1, 0 };
    if (__builtin_expect(!!(__atomic_load_n(&is_cached, __ATOMIC_ACQUIRE)), 1)) return cached_profile;

    G99DeviceProfile resolved = cached_profile;
    char cmd_buf[512] = {0}, vk_buf[512] = {0};
    size_t out_idx = 0;
    G99ModeFlags mf = g99_parse_mode_flags();
    int stage = __atomic_load_n(&g99_ai_stage, __ATOMIC_ACQUIRE);
    int therm = __atomic_load_n(&g99_thermal_guard, __ATOMIC_ACQUIRE);
    size_t table_count = sizeof(G99_PROFILE_TABLE) / sizeof(G99_PROFILE_TABLE[0]);

    if (mf.disabled) { G99DeviceProfile s = { PROFILE_UNIVERSAL_SAFE, 0x13B5, 0x9090, "Mali-G57 (PanVK Stock)", 0, 0, 0, 0 }; resolved = s; g99_apply_mode_modifiers(&resolved, &mf); goto finalize_profile; }
    if (mf.base_preset == 1) { G99DeviceProfile p = { PROFILE_SWITCH_EMU, 0x13B5, 0x9090, "Mali-G57 (Compat FP32)", 0, 1, 0, 0 }; resolved = p; goto apply_mods; }
    if (mf.base_preset == 2) { G99DeviceProfile p = { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 (Speed FP16)", 1, 1, 1, 1 }; resolved = p; goto apply_mods; }
    if (mf.base_preset == 3 || mf.base_preset == 5) { G99DeviceProfile p = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1, 1 }; resolved = p; goto apply_mods; }
    if (mf.base_preset == 4) { G99DeviceProfile p = { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 (Cool/Battery)", 1, 1, 1, 0 }; resolved = p; goto apply_mods; }
    if (mf.base_preset == 6) { G99DeviceProfile p = { PROFILE_SWITCH_EMU, 0x13B5, 0x9090, "Mali-G57 (Switch Turnip FP32)", 0, 1, 0, 0 }; resolved = p; goto apply_mods; }
    if (mf.base_preset == 7) { G99DeviceProfile p = { PROFILE_PS2_EMU, 0x13B5, 0x9090, "Mali-G57 (PS2 GS FP32)", 0, 1, 1, 1 }; resolved = p; goto apply_mods; }
    if (mf.base_preset == 8) { G99DeviceProfile p = { PROFILE_PS3_RSX, 0x13B5, 0x9090, "Mali-G57 (PS3 RSX FP32)", 0, 1, 1, 1 }; resolved = p; goto apply_mods; }
    if (mf.base_preset == 9) { G99DeviceProfile p = { PROFILE_PS4_EMU, 0x13B5, 0x9090, "Mali-G57 (PS4 GCN Tuned)", 1, 1, 0, 0 }; resolved = p; goto apply_mods; }
    if (stage == 2) { G99DeviceProfile p = { PROFILE_SWITCH_EMU, 0x13B5, 0x9090, "Mali-G57 (AI Crash-Shield)", 0, 1, 0, 0 }; resolved = p; goto apply_mods; }

    char raw_cmdline[1024] = {0};
    FILE *f = fopen("/proc/self/cmdline", "rb");
    if (f) {
        size_t n = fread(raw_cmdline, 1, sizeof(raw_cmdline) - 1, f);
        fclose(f);
        size_t pos = 0;
        while (pos < n && out_idx < sizeof(cmd_buf) - 2) {
            const char *arg = &raw_cmdline[pos];
            size_t alen = strlen(arg);
            if (alen > 0) {
                const char *base = arg;
                for (size_t k = 0; k < alen; k++) if (arg[k] == '/' || arg[k] == '\\') base = &arg[k + 1];
                while (*base && out_idx < sizeof(cmd_buf) - 2) cmd_buf[out_idx++] = (char)tolower((unsigned char)*base++);
                cmd_buf[out_idx++] = ' ';
            }
            pos += alen + 1;
        }
    }
    cmd_buf[out_idx] = '\0';

    for (size_t i = 0; i < table_count; i++) {
        if (strstr(cmd_buf, G99_PROFILE_TABLE[i].keyword)) { resolved = G99_PROFILE_TABLE[i].profile; break; }
    }

    if (resolved.type != PROFILE_NATIVE_PORT && (vk_app_name || vk_engine_name)) {
        out_idx = 0;
        const char *vk_in[2] = { vk_engine_name, vk_app_name };
        for (int v = 0; v < 2; v++) {
            if (vk_in[v]) {
                const char *src = vk_in[v];
                while (*src && out_idx < sizeof(vk_buf) - 2) vk_buf[out_idx++] = (char)tolower((unsigned char)*src++);
                vk_buf[out_idx++] = ' ';
            }
        }
        vk_buf[out_idx] = '\0';

        if (strstr(vk_buf, "vkd3d")) { G99DeviceProfile d = { PROFILE_PC_VKD3D, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060 (DX12 FP32)", 0, 1, 1, 1 }; resolved = d; goto apply_mods; }
        if ((resolved.type == PROFILE_SWITCH_EMU || resolved.type == PROFILE_SWITCH_NCE_HYBRID) &&
            (strstr(vk_buf, "pokemon") || strstr(vk_buf, "pikachu") || strstr(vk_buf, "eevee") || strstr(vk_buf, "arceus") || strstr(vk_buf, "scarlet") || strstr(vk_buf, "violet"))) {
            G99DeviceProfile pk = { PROFILE_SWITCH_NCE_HYBRID, 0x13B5, 0x9090, "Mali-G57 (Switch NCE Hybrid)", 0, 1, 1, 0 };
            resolved = pk; goto apply_mods;
        }
        for (size_t i = 0; i < table_count; i++) {
            if (strstr(vk_buf, G99_PROFILE_TABLE[i].keyword)) { resolved = G99_PROFILE_TABLE[i].profile; goto apply_mods; }
        }
        if (resolved.type == PROFILE_UNIVERSAL_SAFE && (strstr(vk_buf, "dxvk") || strstr(vk_buf, "zink") || strstr(vk_buf, "wine"))) {
            G99DeviceProfile pc = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1, 1 }; resolved = pc;
        }
    }

apply_mods:
    g99_apply_mode_modifiers(&resolved, &mf);
finalize_profile:
    if (!mf.disabled) {
        if (resolved.no_error) setenv("MESA_NO_ERROR", "1", 0);
        if (resolved.submit_thread) setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
    }
    g99_write_diagnostic_log(&resolved, &mf, stage, therm);
    cached_profile = resolved;
    __atomic_store_n(&is_cached, 1, __ATOMIC_RELEASE);
    return cached_profile;
}

static inline G99DeviceProfile g99_detect_profile(void) { return g99_detect_profile_with_vk(NULL, NULL); }

__attribute__((constructor))
static void g99_driver_bootstrap(void) {
    g99_detect_silicon();
    G99ModeFlags mf = g99_parse_mode_flags();
    if (mf.disabled) { g99_detect_profile(); return; }

    int therm = g99_check_thermal_battery();
    __atomic_store_n(&g99_thermal_guard, therm, __ATOMIC_RELEASE);
    int cool_active = (mf.base_preset == 4 || therm == 1);
    g99_resume_prio = cool_active ? 2 : -2;

    (void)setpriority(PRIO_PROCESS, 0, g99_resume_prio);
    (void)mlock(G99_PROFILE_TABLE, sizeof(G99_PROFILE_TABLE));

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = g99_resume_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    (void)sigaction(SIGCONT, &sa, NULL);

    setenv("PAN_I_WANT_A_BROKEN_VULKAN_DRIVER", "1", 0);
    setenv("NIR_DEBUG", "novalidate", 0);
    setenv("MESA_VK_WSI_PRESENT_MODE", (mf.mod_wsi == 2) ? "mailbox" : "fifo", 0);
    setenv("MESA_VK_WSI_FORCE_MIN_IMAGE_COUNT", "3", 0);
    setenv("MESA_VK_WSI_FORCE_SWAPCHAIN_TO_CURRENT_EXTENT", "1", 0);
    setenv("MESA_VK_WSI_FORCE_BGRA8_UNORM", "1", 0);
    setenv("MESA_VK_IGNORE_CONFORMANCE_WARNING", "1", 0);
    setenv("MESA_VK_ABORT_ON_DEVICE_LOSS", "0", 0);
    setenv("VK_LOADER_LAYERS_DISABLE", "~implicit~", 0);
    setenv("MESA_SHADER_CACHE_DISABLE", "false", 1);
    setenv("MESA_GLSL_CACHE_DISABLE", "false", 1);
    setenv("VK_LOADER_DEBUG", "none", 0);
    setenv("MESA_EXTENSION_MAX_YEAR", "2026", 0);

    char raw_cmd[512] = {0};
    FILE *cf = fopen("/proc/self/cmdline", "rb");
    if (cf) {
        size_t cn = fread(raw_cmd, 1, sizeof(raw_cmd) - 1, cf);
        fclose(cf);
        if (cn > 0 && raw_cmd[0]) {
            int is_sub = (strchr(raw_cmd, ':') != NULL);
            char pkg[192] = {0};
            size_t bi = 0;
            for (size_t j = 0; j < cn && raw_cmd[j] && raw_cmd[j] != ':' && bi < sizeof(pkg) - 1; j++) pkg[bi++] = raw_cmd[j];

            char cands[4][320];
            int cc = 0;
            memset(cands, 0, sizeof(cands));
            if (strchr(pkg, '.') && !strchr(pkg, '/') && !strchr(pkg, '\\')) {
                unsigned int uid = (unsigned int)(getuid() / 100000);
                snprintf(cands[cc++], 320, "/data/user/%u/%s/cache", uid, pkg);
                snprintf(cands[cc++], 320, "/data/data/%s/cache", pkg);
            }
            if (getenv("XDG_CACHE_HOME")) snprintf(cands[cc++], 320, "%s", getenv("XDG_CACHE_HOME"));
            if (getenv("TMPDIR")) snprintf(cands[cc++], 320, "%s", getenv("TMPDIR"));

            for (int c = 0; c < cc; c++) {
                mkdir(cands[c], 0700);
                if (access(cands[c], W_OK) == 0) {
                    snprintf(g99_app_cache_dir, sizeof(g99_app_cache_dir), "%s", cands[c]);
                    if (!getenv("MESA_SHADER_CACHE_DIR") && !getenv("XDG_CACHE_HOME")) setenv("MESA_SHADER_CACHE_DIR", cands[c], 0);
                    break;
                }
            }

            if (g99_app_cache_dir[0] && !is_sub) {
                int full_warm = 0;
                if (mf.base_preset == 0) {
                    uint32_t hash = g99_fnv1a_cmdline(raw_cmd, cn);
                    snprintf(g99_mem_file_path, sizeof(g99_mem_file_path), "%s/g99_mem_%08x.bin", g99_app_cache_dir, hash);
                    if (mf.reset_mem) unlink(g99_mem_file_path);
                    G99AdaptiveMem mem;
                    memset(&mem, 0, sizeof(mem));
                    int mfd = open(g99_mem_file_path, O_RDONLY);
                    if (mfd >= 0) {
                        ssize_t r = read(mfd, &mem, sizeof(mem));
                        close(mfd);
                        if (r != (ssize_t)sizeof(mem) || mem.magic != G99_MEM_MAGIC) memset(&mem, 0, sizeof(mem));
                    }
                    mem.magic = G99_MEM_MAGIC;
                    int stage = (mem.tier == 1 || mem.stutters >= 1) ? 1 : 0;
                    if (mem.active == 1) { if (mem.crashes < 250) mem.crashes++; stage = 2; }
                    else if (mem.crashes > 0) stage = 2;
                    if (stage == 1) full_warm = 1;
                    __atomic_store_n(&g99_ai_stage, stage, __ATOMIC_RELEASE);
                    size_t cbytes = g99_measure_cache_bytes(g99_app_cache_dir);
                    uint32_t snap = (uint32_t)(cbytes / (256U * 1024U));
                    mem.cache_snap = (snap > 250U) ? 250U : (uint8_t)snap;
                    struct timespec ts;
                    if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) mem.start_sec = (uint32_t)ts.tv_sec;
                    mem.active = 1;
                    mfd = open(g99_mem_file_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
                    if (mfd >= 0) { (void)write(mfd, &mem, sizeof(mem)); close(mfd); }
                }
                G99DeviceProfile pre_p = g99_detect_profile();
                if (pre_p.type == PROFILE_SWITCH_NCE_HYBRID) full_warm = 1;
                g99_prefetched_bytes = g99_prewarm_shader_cache(g99_app_cache_dir, full_warm);
            }
        }
    }

    int cur_stage = __atomic_load_n(&g99_ai_stage, __ATOMIC_ACQUIRE);
    G99DeviceProfile prof = g99_detect_profile();

    if (mf.mod_cache == 2) {
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_DISK_CACHE_SINGLE_FILE", "1", 0);
    } else {
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_DISK_CACHE_DATABASE", "1", 0);
        setenv("MESA_DISK_CACHE_DATABASE_NUM_BACKUPS", "2", 0);
        setenv("MESA_DISK_CACHE_COMBINE_RW_WITH_RO_FOZ", "1", 0);
    }

    int no_afbc = (prof.type == PROFILE_SWITCH_EMU || prof.type == PROFILE_SWITCH_NCE_HYBRID ||
                   prof.type == PROFILE_XBOX360_XENOS || prof.type == PROFILE_PS2_EMU ||
                   prof.type == PROFILE_PS3_RSX || prof.type == PROFILE_PC_VKD3D ||
                   mf.base_preset == 1 || mf.base_preset == 6 || mf.base_preset == 7 || mf.base_preset == 8 || cur_stage == 2);
    if (mf.mod_afbc == -1) no_afbc = 1;
    else if (mf.mod_afbc == 1) no_afbc = 0;

    int go_fast = (mf.mod_fast == 1 || prof.type == PROFILE_SWITCH_NCE_HYBRID ||
                   prof.type == PROFILE_NATIVE_PORT || prof.type == PROFILE_PC_DXVK || prof.type == PROFILE_VITA_XBOX_RETRO);
    int no_crc = (mf.mod_nocrc == 1 || (!cool_active && (prof.type == PROFILE_SWITCH_NCE_HYBRID ||
                  prof.type == PROFILE_NATIVE_PORT || prof.type == PROFILE_PC_DXVK)));

    if (no_afbc && go_fast && no_crc) setenv("PAN_MESA_DEBUG", "noafbc,nocrc,gofaster", 0);
    else if (no_afbc && go_fast) setenv("PAN_MESA_DEBUG", "noafbc,gofaster", 0);
    else if (no_afbc) setenv("PAN_MESA_DEBUG", "noafbc", 0);
    else if (go_fast && no_crc) setenv("PAN_MESA_DEBUG", "nocrc,gofaster", 0);
    else if (go_fast) setenv("PAN_MESA_DEBUG", "gofaster", 0);

    if (prof.no_error) setenv("MESA_NO_ERROR", "1", 0);
    if (prof.submit_thread) setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
}

__attribute__((destructor))
static void g99_driver_shutdown(void) {
    if (!g99_mem_file_path[0]) return;
    G99AdaptiveMem mem;
    memset(&mem, 0, sizeof(mem));
    int mfd = open(g99_mem_file_path, O_RDONLY);
    if (mfd >= 0) {
        ssize_t r = read(mfd, &mem, sizeof(mem));
        close(mfd);
        if (r == (ssize_t)sizeof(mem) && mem.magic == G99_MEM_MAGIC) {
            struct timespec ts;
            uint32_t elapsed = 60U;
            if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) elapsed = (uint32_t)ts.tv_sec - mem.start_sec;
            size_t end_bytes = g99_measure_cache_bytes(g99_app_cache_dir);
            uint32_t end_snap = (uint32_t)(end_bytes / (256U * 1024U));
            int cache_grew = (end_snap > (uint32_t)mem.cache_snap + 1U) ? 1 : 0;
            int exit_temp = g99_read_sysfs_int("/sys/class/power_supply/battery/temp", 320);

            mem.active = 0;
            if (cache_grew) mem.tier = 1;
            if (elapsed < 120U && !cache_grew) {
                if (mem.stutters < 250) mem.stutters++;
                mem.tier = 1;
                mem.clean_runs = 0;
            } else if (elapsed >= 60U) {
                if (mem.clean_runs < 250) mem.clean_runs++;
                if (mem.stutters > 0) mem.stutters--;
                if (exit_temp >= 430 || elapsed >= 2700U) mem.tier = 1;
                if (mem.clean_runs >= 2 && mem.crashes > 0) mem.crashes = 0;
            }
            mfd = open(g99_mem_file_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
            if (mfd >= 0) { (void)write(mfd, &mem, sizeof(mem)); close(mfd); }
        }
    }
}

#ifdef __cplusplus
}
#endif

#endif /* G99_AUTO_PROFILE_H */
