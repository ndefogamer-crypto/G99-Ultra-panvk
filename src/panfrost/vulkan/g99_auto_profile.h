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
    PROFILE_SWITCH_FAST,
    PROFILE_SWITCH_OPENWORLD,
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
    uint32_t pad;
    uint32_t start_sec;
} G99AdaptiveMem;

#define G99_MEM_MAGIC 0x4739394DU

static const G99LookupEntry G99_PROFILE_TABLE[] = {
    { "nstrainer",   { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "fuzzy",       { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "gtav",        { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "gta5",        { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "playgtav",    { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
    { "xhyn",        { PROFILE_NATIVE_PORT,     0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 0 } },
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
    { "termux",      { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "pluvia",      { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { ".exe",        { PROFILE_PC_DXVK,         0x10DE, 0x2504, "NVIDIA GeForce RTX 3060",       1, 1, 1, 1 } },
    { "shadps4",     { PROFILE_PS4_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "bachata",     { PROFILE_PS4_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "onrps4",      { PROFILE_PS4_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "kiteps4",     { PROFILE_PS4_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)",  1, 1, 0, 0 } },
    { "xenia",       { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "ax360e",      { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "xbox360",     { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "pes2018",     { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "pes18",       { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "xanite",      { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "xendroid",    { PROFILE_XBOX360_XENOS,   0x13B5, 0x9090, "Mali-G57 MC2 (X360 Xenos FP32)",0, 1, 1, 1 } },
    { "armsx3",      { PROFILE_PS3_RSX,         0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },
    { "rpcs3",       { PROFILE_PS3_RSX,         0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },
    { "aps3e",       { PROFILE_PS3_RSX,         0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)",   0, 1, 1, 1 } },
    { "armsx2",      { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "aethersx2",   { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "nethersx2",   { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "pcsx2",       { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "play!",       { PROFILE_PS2_EMU,         0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)",    0, 1, 1, 1 } },
    { "peanut",      { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch NCE)",     0, 1, 0, 0 } },
    { "cherry",      { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch NCE)",     0, 1, 0, 0 } },
    { "eden",        { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "yuzu",        { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "sudachi",     { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "citron",      { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "uzuy",        { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "nyushu",      { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "skyline",     { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "strato",      { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "hokkaido",    { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "kenji",       { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "ryujinx",     { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "eggns",       { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "suyu",        { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "torzu",       { PROFILE_SWITCH_EMU,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)",  0, 1, 0, 0 } },
    { "xemu",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "cxbx",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "xbx",         { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "duckstation", { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "vita3k",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "mucore",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "hakux",       { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "cemu",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "dolphin",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "mmjr",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "citra",       { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "lime3ds",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "azahar",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "borked3ds",   { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "melonds",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "drastic",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "ppsspp",      { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "mupen64",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "flycast",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "redream",     { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "yaba",        { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "retroarch",   { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } },
    { "lemuroid",    { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (Retro Fast)",    1, 1, 1, 1 } }
};

/* Switch Sub-Profiles: Sports/Frostbite & Anime/UE4 (FP16 + 4G FOZ) vs. Open-World (FP32 + 4G FOZ) */
static const G99LookupEntry G99_SWITCH_GAME_TABLE[] = {
    { "fc 27",        { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "fc27",         { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "fc 26",        { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "fc26",         { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "fc 25",        { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "fc 24",        { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "ea sports fc", { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "fifa",         { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "frostbite",    { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Frostbite)", 1, 1, 0, 0 } },
    { "naruto",       { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Anime FP16)",1, 1, 0, 0 } },
    { "dragon ball",  { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Anime FP16)",1, 1, 0, 0 } },
    { "dragonball",   { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Anime FP16)",1, 1, 0, 0 } },
    { "demon slayer", { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Anime FP16)",1, 1, 0, 0 } },
    { "persona 5",    { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Anime FP16)",1, 1, 0, 0 } },
    { "sonic",        { PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch UE4 FP16)",  1, 1, 0, 0 } },
    { "monster hunter",{PROFILE_SWITCH_FAST,      0x13B5, 0x9090, "Mali-G57 MC2 (Switch Fast FP16)", 1, 1, 0, 0 } },
    { "zelda",        { PROFILE_SWITCH_OPENWORLD, 0x13B5, 0x9090, "Mali-G57 MC2 (Switch OpenWorld)", 0, 1, 0, 0 } },
    { "breath of the",{ PROFILE_SWITCH_OPENWORLD, 0x13B5, 0x9090, "Mali-G57 MC2 (Switch OpenWorld)", 0, 1, 0, 0 } },
    { "tears of the", { PROFILE_SWITCH_OPENWORLD, 0x13B5, 0x9090, "Mali-G57 MC2 (Switch OpenWorld)", 0, 1, 0, 0 } },
    { "mario odyssey",{ PROFILE_SWITCH_OPENWORLD, 0x13B5, 0x9090, "Mali-G57 MC2 (Switch OpenWorld)", 0, 1, 0, 0 } },
    { "mario kart",   { PROFILE_SWITCH_OPENWORLD, 0x13B5, 0x9090, "Mali-G57 MC2 (Switch OpenWorld)", 0, 1, 0, 0 } },
    { "red dead",     { PROFILE_SWITCH_OPENWORLD, 0x13B5, 0x9090, "Mali-G57 MC2 (Switch OpenWorld)", 0, 1, 0, 0 } },
    { "witcher",      { PROFILE_SWITCH_OPENWORLD, 0x13B5, 0x9090, "Mali-G57 MC2 (Switch OpenWorld)", 0, 1, 0, 0 } }
};

static int g99_ai_recover_compat = 0;
static int g99_ai_promote_foz = 0;
static int g99_log_written = 0;
static char g99_app_cache_dir[320] = {0};
static char g99_mem_file_path[360] = {0};

static inline void g99_pin_compiler_thread(void) {
#if defined(__linux__) && defined(CPU_SET)
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    for (int c = 0; c < 6; c++) CPU_SET(c, &cpuset);
    sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
#endif
}

static inline void g99_restore_all_cores(void) {
#if defined(__linux__) && defined(CPU_SET)
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    for (int c = 0; c < 8; c++) CPU_SET(c, &cpuset);
    sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
#endif
}

/* Dynamic RAM-Scaling Shader Cache Pre-Warmer (64MB if >=1.8GB free, 32MB if 1.1-1.8GB, 0MB if <1.1GB) */
static inline size_t g99_prewarm_shader_cache(const char *cache_dir) {
    if (cache_dir == NULL || cache_dir[0] == '\0') return 0;
    uint64_t avail_kb = 0;
    FILE *mf = fopen("/proc/meminfo", "r");
    if (mf) {
        char line[128];
        while (fgets(line, sizeof(line), mf)) {
            if (strncmp(line, "MemAvailable:", 13) == 0) {
                avail_kb = strtoull(line + 13, NULL, 10);
                break;
            }
        }
        fclose(mf);
    }
    size_t budget = 0;
    if (avail_kb >= 1800000ULL) budget = 64U * 1024U * 1024U;
    else if (avail_kb >= 1100000ULL) budget = 32U * 1024U * 1024U;
    else return 0;

    DIR *d = opendir(cache_dir);
    if (!d) return 0;
    size_t prefetched = 0;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL && prefetched < budget) {
        if (ent->d_name[0] == '.') continue;
        if (strstr(ent->d_name, ".foz") || strstr(ent->d_name, "mesa_shader") || strstr(ent->d_name, ".bin")) {
            char fpath[512];
            snprintf(fpath, sizeof(fpath), "%s/%s", cache_dir, ent->d_name);
            int pfd = open(fpath, O_RDONLY);
            if (pfd >= 0) {
                struct stat st;
                if (fstat(pfd, &st) == 0 && S_ISREG(st.st_mode) && st.st_size > 0) {
                    size_t chunk = (size_t)st.st_size;
                    if (prefetched + chunk > budget) chunk = budget - prefetched;
#if defined(POSIX_FADV_SEQUENTIAL) && defined(POSIX_FADV_WILLNEED)
                    (void)posix_fadvise(pfd, 0, (off_t)chunk, POSIX_FADV_SEQUENTIAL);
                    (void)posix_fadvise(pfd, 0, (off_t)chunk, POSIX_FADV_WILLNEED);
#endif
                    prefetched += chunk;
                }
                close(pfd);
            }
        }
    }
    closedir(d);
    return prefetched;
}

static inline uint32_t g99_fnv1a_cmdline(const char *buf, size_t len) {
    uint32_t h = 2166136261U;
    size_t pos = 0;
    while (pos < len) {
        const char *arg = &buf[pos];
        size_t alen = strlen(arg);
        if (alen > 0) {
            int all_digits = 1;
            for (size_t k = 0; k < alen; k++) {
                if (!isdigit((unsigned char)arg[k])) { all_digits = 0; break; }
            }
            if (!all_digits) {
                const char *base = arg;
                for (size_t k = 0; k < alen; k++) {
                    if (arg[k] == '/' || arg[k] == '\\') base = &arg[k + 1];
                }
                while (*base) {
                    h ^= (uint32_t)(unsigned char)tolower((unsigned char)*base++);
                    h *= 16777619U;
                }
                h ^= 0x20U;
                h *= 16777619U;
            }
        }
        pos += alen + 1;
    }
    return h;
}

typedef struct {
    int disabled;
    int reset_mem;
    int base_preset;
    int mod_afbc;
    int mod_fp;
    int mod_submit;
    int mod_rtx;
    int mod_wsi;
    int mod_cache;
} G99ModeFlags;

static inline G99ModeFlags g99_parse_mode_flags(void) {
    G99ModeFlags f;
    memset(&f, 0, sizeof(f));
    const char *batt = getenv("G99_BATTERY");
    if (batt != NULL && batt[0] == '1') f.base_preset = 4;

    const char *raw = getenv("G99_MODE");
    if (raw == NULL || raw[0] == '\0') return f;

    char buf[128] = {0};
    snprintf(buf, sizeof(buf), "%s", raw);
    char *saveptr = NULL;
    char *tok = strtok_r(buf, ",; ", &saveptr);
    while (tok != NULL) {
        if (strcasecmp(tok, "off") == 0 || strcasecmp(tok, "disable") == 0 || strcasecmp(tok, "stock") == 0) f.disabled = 1;
        else if (strcasecmp(tok, "reset") == 0) f.reset_mem = 1;
        else if (strcasecmp(tok, "compat") == 0 || strcasecmp(tok, "safe") == 0) f.base_preset = 1;
        else if (strcasecmp(tok, "speed") == 0 || strcasecmp(tok, "fast") == 0) f.base_preset = 2;
        else if (strcasecmp(tok, "extreme") == 0 || strcasecmp(tok, "rtx") == 0) { f.base_preset = 3; f.mod_rtx = 1; }
        else if (strcasecmp(tok, "cool") == 0 || strcasecmp(tok, "battery") == 0) f.base_preset = 4;
        else if (strcasecmp(tok, "pc") == 0) f.base_preset = 5;
        else if (strcasecmp(tok, "switch") == 0) f.base_preset = 6;
        else if (strcasecmp(tok, "ps2") == 0) f.base_preset = 7;
        else if (strcasecmp(tok, "ps3") == 0) f.base_preset = 8;
        else if (strcasecmp(tok, "ps4") == 0) f.base_preset = 9;
        else if (strcasecmp(tok, "noafbc") == 0) f.mod_afbc = -1;
        else if (strcasecmp(tok, "afbc") == 0) f.mod_afbc = 1;
        else if (strcasecmp(tok, "fp16") == 0) f.mod_fp = 1;
        else if (strcasecmp(tok, "fp32") == 0) f.mod_fp = -1;
        else if (strcasecmp(tok, "sync") == 0) f.mod_submit = -1;
        else if (strcasecmp(tok, "async") == 0) f.mod_submit = 1;
        else if (strcasecmp(tok, "fifo") == 0) f.mod_wsi = 1;
        else if (strcasecmp(tok, "mailbox") == 0) f.mod_wsi = 2;
        else if (strcasecmp(tok, "foz") == 0) f.mod_cache = 1;
        else if (strcasecmp(tok, "singlefile") == 0) f.mod_cache = 2;
        tok = strtok_r(NULL, ",; ", &saveptr);
    }
    return f;
}

static inline void g99_apply_mode_modifiers(G99DeviceProfile *p, const G99ModeFlags *f) {
    if (f->mod_fp == 1) p->force_fp16 = 1;
    else if (f->mod_fp == -1) p->force_fp16 = 0;
    if (f->mod_submit == 1) p->submit_thread = 1;
    else if (f->mod_submit == -1) p->submit_thread = 0;
    if (f->mod_rtx == 1) {
        p->vendor_id = 0x10DE;
        p->device_id = 0x2504;
        p->device_name = "NVIDIA GeForce RTX 3060";
    }
}

static inline void g99_write_diagnostic_log(const G99DeviceProfile *prof, const G99ModeFlags *f, int ai_rec, int ai_foz) {
    const char *log_env = getenv("G99_LOG");
    if (log_env == NULL || log_env[0] != '1') return;
    if (__atomic_exchange_n(&g99_log_written, 1, __ATOMIC_ACQ_REL) != 0) return;
    const char *target_dir = g99_app_cache_dir[0] != '\0' ? g99_app_cache_dir :
        (getenv("MESA_SHADER_CACHE_DIR") ? getenv("MESA_SHADER_CACHE_DIR") :
        (getenv("TMPDIR") ? getenv("TMPDIR") : "/data/local/tmp"));
    char log_path[384] = {0};
    snprintf(log_path, sizeof(log_path), "%s/g99_driver.log", target_dir);
    FILE *lf = fopen(log_path, "w");
    if (lf) {
        const char *pan_dbg = getenv("PAN_MESA_DEBUG");
        const char *db_env = getenv("MESA_DISK_CACHE_DATABASE");
        const char *sf_env = getenv("MESA_DISK_CACHE_SINGLE_FILE");
        fprintf(lf,
                "G99 Ultra Universal PanVK v15 Diagnostic\n"
                "Device Name    : %s\nVendor/Device  : 0x%04X / 0x%04X\n"
                "Profile ID     : %d (preset=%d, ai_recover=%d, ai_foz=%d)\n"
                "Shader Math    : %s\nAFBC State     : %s\nSubmit Thread  : %s\n"
                "Cache Backend  : %s\nMemory Slot    : %s\n",
                prof->device_name, prof->vendor_id, prof->device_id,
                (int)prof->type, f->base_preset, ai_rec, ai_foz,
                prof->force_fp16 ? "FP16 Fast" : "FP32 Strict",
                (pan_dbg && strstr(pan_dbg, "noafbc")) ? "Disabled (noafbc)" : "Enabled (Full AFBC)",
                prof->submit_thread ? "Async Background" : "Low-Latency Direct",
                (db_env && db_env[0] == '1') ? "4G FOZ ZSTD Database" :
                ((sf_env && sf_env[0] == '1') ? "1G Single-File ZSTD" : "Standard ZSTD"),
                g99_mem_file_path[0] ? g99_mem_file_path : "none");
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
    G99ModeFlags mf = g99_parse_mode_flags();
    int ai_rec = __atomic_load_n(&g99_ai_recover_compat, __ATOMIC_ACQUIRE);
    int ai_foz = __atomic_load_n(&g99_ai_promote_foz, __ATOMIC_ACQUIRE);
    size_t table_count = sizeof(G99_PROFILE_TABLE) / sizeof(G99_PROFILE_TABLE[0]);
    size_t sw_count = sizeof(G99_SWITCH_GAME_TABLE) / sizeof(G99_SWITCH_GAME_TABLE[0]);

    if (mf.disabled) {
        G99DeviceProfile stock_p = { PROFILE_UNIVERSAL_SAFE, 0x13B5, 0x9090, "ARM Mali-G57 MC2 (PanVK Stock)", 0, 0, 0, 0 };
        resolved = stock_p;
        goto finalize_profile;
    }
    if (mf.base_preset == 1) {
        G99DeviceProfile p = { PROFILE_SWITCH_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (G99 Compat FP32)", 0, 1, 0, 0 };
        resolved = p; goto apply_mods;
    }
    if (mf.base_preset == 2) {
        G99DeviceProfile p = { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (G99 Speed FP16)", 1, 1, 1, 1 };
        resolved = p; goto apply_mods;
    }
    if (mf.base_preset == 3) {
        G99DeviceProfile p = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1, 1 };
        resolved = p; goto apply_mods;
    }
    if (mf.base_preset == 4) {
        G99DeviceProfile p = { PROFILE_VITA_XBOX_RETRO, 0x13B5, 0x9090, "Mali-G57 MC2 (G99 Cool/Battery)", 1, 1, 1, 0 };
        resolved = p; goto apply_mods;
    }
    if (mf.base_preset == 5) {
        G99DeviceProfile p = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1, 1 };
        resolved = p; goto apply_mods;
    }
    if (mf.base_preset == 6) {
        G99DeviceProfile p = { PROFILE_SWITCH_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (Switch Turnip)", 0, 1, 0, 0 };
        resolved = p; goto apply_mods;
    }
    if (mf.base_preset == 7) {
        G99DeviceProfile p = { PROFILE_PS2_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (PS2 GS FP32)", 0, 1, 1, 1 };
        resolved = p; goto apply_mods;
    }
    if (mf.base_preset == 8) {
        G99DeviceProfile p = { PROFILE_PS3_RSX, 0x13B5, 0x9090, "Mali-G57 MC2 (PS3 RSX FP32)", 0, 1, 1, 1 };
        resolved = p; goto apply_mods;
    }
    if (mf.base_preset == 9) {
        G99DeviceProfile p = { PROFILE_PS4_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (PS4 GCN Tuned)", 1, 1, 0, 0 };
        resolved = p; goto apply_mods;
    }
    if (ai_rec) {
        G99DeviceProfile p = { PROFILE_SWITCH_EMU, 0x13B5, 0x9090, "Mali-G57 MC2 (G99 AI Safe Recovery)", 0, 1, 0, 0 };
        resolved = p; goto apply_mods;
    }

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
                    if (arg[k] == '/' || arg[k] == '\\') base = &arg[k + 1];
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

    for (size_t i = 0; i < table_count; i++) {
        if (strstr(cmd_buf, G99_PROFILE_TABLE[i].keyword) != NULL) {
            resolved = G99_PROFILE_TABLE[i].profile;
            break;
        }
    }

    if (vk_app_name != NULL || vk_engine_name != NULL) {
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

        /* Switch Per-Game Tier Detection (FC 27 / Frostbite / Anime FP16 vs. Open-World FP32) */
        if (resolved.type == PROFILE_SWITCH_EMU) {
            for (size_t s = 0; s < sw_count; s++) {
                if (strstr(vk_buf, G99_SWITCH_GAME_TABLE[s].keyword) != NULL ||
                    strstr(cmd_buf, G99_SWITCH_GAME_TABLE[s].keyword) != NULL) {
                    resolved = G99_SWITCH_GAME_TABLE[s].profile;
                    goto apply_mods;
                }
            }
        } else if (resolved.type != PROFILE_NATIVE_PORT) {
            for (size_t i = 0; i < table_count; i++) {
                if (strstr(vk_buf, G99_PROFILE_TABLE[i].keyword) != NULL) {
                    resolved = G99_PROFILE_TABLE[i].profile;
                    goto apply_mods;
                }
            }
            if (resolved.type == PROFILE_UNIVERSAL_SAFE &&
                (strstr(vk_buf, "dxvk") || strstr(vk_buf, "vkd3d") || strstr(vk_buf, "zink") || strstr(vk_buf, "wine"))) {
                G99DeviceProfile pc = { PROFILE_PC_DXVK, 0x10DE, 0x2504, "NVIDIA GeForce RTX 3060", 1, 1, 1, 1 };
                resolved = pc;
            }
        }
    }

apply_mods:
    g99_apply_mode_modifiers(&resolved, &mf);

finalize_profile:
    if (!mf.disabled) {
        if (resolved.no_error) setenv("MESA_NO_ERROR", "1", 0);
        if (resolved.submit_thread) setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
        if (resolved.type == PROFILE_SWITCH_FAST || resolved.type == PROFILE_SWITCH_OPENWORLD) {
            setenv("MESA_SHADER_CACHE_MAX_SIZE", "4G", 1);
            setenv("MESA_GLSL_CACHE_MAX_SIZE", "4G", 1);
            setenv("MESA_DISK_CACHE_DATABASE", "1", 1);
            unsetenv("MESA_DISK_CACHE_SINGLE_FILE");
        }
    }
    g99_write_diagnostic_log(&resolved, &mf, ai_rec, ai_foz);
    cached_profile = resolved;
    __atomic_store_n(&is_cached, 1, __ATOMIC_RELEASE);
    return cached_profile;
}

static inline G99DeviceProfile g99_detect_profile(void) {
    return g99_detect_profile_with_vk(NULL, NULL);
}

__attribute__((constructor))
static void g99_driver_bootstrap(void) {
    G99ModeFlags mf = g99_parse_mode_flags();
    if (mf.disabled) {
        g99_detect_profile();
        return;
    }

    (void)setpriority(PRIO_PROCESS, 0, (mf.base_preset == 4) ? 2 : -4);
    (void)mlock(G99_PROFILE_TABLE, sizeof(G99_PROFILE_TABLE));
    (void)mlock(G99_SWITCH_GAME_TABLE, sizeof(G99_SWITCH_GAME_TABLE));

    setenv("PAN_I_WANT_A_BROKEN_VULKAN_DRIVER", "1", 0);
    setenv("NIR_DEBUG", "novalidate", 0);
    setenv("MESA_VK_WSI_PRESENT_MODE", (mf.mod_wsi == 2) ? "mailbox" : "fifo", 0);
    setenv("MESA_VK_IGNORE_CONFORMANCE_WARNING", "1", 0);
    setenv("MESA_VK_ABORT_ON_DEVICE_LOSS", "0", 0);
    setenv("VK_LOADER_LAYERS_DISABLE", "~implicit~", 0);
    setenv("MESA_SHADER_CACHE_DISABLE", "false", 1);
    setenv("MESA_GLSL_CACHE_DISABLE", "false", 1);
    setenv("MESA_SHADER_CACHE_DISABLE_CLEANUP", "1", 0);
    setenv("MESA_SHADER_CACHE_MAX_THREADS", "2", 0);
    setenv("VK_LOADER_DEBUG", "none", 0);
    setenv("MESA_EXTENSION_MAX_YEAR", "2026", 0);

    char raw_cmd[512] = {0};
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

            char candidates[4][320];
            int cand_count = 0;
            memset(candidates, 0, sizeof(candidates));
            if (strchr(base_pkg, '.') != NULL && strchr(base_pkg, '/') == NULL && strchr(base_pkg, '\\') == NULL) {
                unsigned int uid_num = (unsigned int)(getuid() / 100000);
                snprintf(candidates[cand_count++], 320, "/data/user/%u/%s/cache", uid_num, base_pkg);
                snprintf(candidates[cand_count++], 320, "/data/data/%s/cache", base_pkg);
            }
            if (getenv("XDG_CACHE_HOME") != NULL) {
                snprintf(candidates[cand_count++], 320, "%s", getenv("XDG_CACHE_HOME"));
            }
            if (getenv("TMPDIR") != NULL) {
                snprintf(candidates[cand_count++], 320, "%s", getenv("TMPDIR"));
            }

            for (int c = 0; c < cand_count; c++) {
                mkdir(candidates[c], 0700);
                if (access(candidates[c], W_OK) == 0) {
                    snprintf(g99_app_cache_dir, sizeof(g99_app_cache_dir), "%s", candidates[c]);
                    if (getenv("MESA_SHADER_CACHE_DIR") == NULL && getenv("XDG_CACHE_HOME") == NULL) {
                        setenv("MESA_SHADER_CACHE_DIR", candidates[c], 0);
                    }
                    break;
                }
            }

            if (g99_app_cache_dir[0] != '\0' && !is_subprocess) {
                (void)g99_prewarm_shader_cache(g99_app_cache_dir);
                if (mf.base_preset == 0) {
                    uint32_t game_hash = g99_fnv1a_cmdline(raw_cmd, cn);
                    snprintf(g99_mem_file_path, sizeof(g99_mem_file_path), "%s/g99_mem_%08x.bin", g99_app_cache_dir, game_hash);
                    if (mf.reset_mem) {
                        unlink(g99_mem_file_path);
                    }
                    G99AdaptiveMem mem;
                    memset(&mem, 0, sizeof(mem));
                    int mfd = open(g99_mem_file_path, O_RDONLY);
                    if (mfd >= 0) {
                        ssize_t r = read(mfd, &mem, sizeof(mem));
                        close(mfd);
                        if (r != (ssize_t)sizeof(mem) || mem.magic != G99_MEM_MAGIC) {
                            memset(&mem, 0, sizeof(mem));
                        }
                    }
                    mem.magic = G99_MEM_MAGIC;
                    if (mem.active == 1) {
                        if (mem.crashes < 250) mem.crashes++;
                        __atomic_store_n(&g99_ai_recover_compat, 1, __ATOMIC_RELEASE);
                    } else if (mem.crashes > 0) {
                        __atomic_store_n(&g99_ai_recover_compat, 1, __ATOMIC_RELEASE);
                    }
                    if (mem.stutters >= 1) {
                        __atomic_store_n(&g99_ai_promote_foz, 1, __ATOMIC_RELEASE);
                    }
                    struct timespec ts;
                    if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
                        mem.start_sec = (uint32_t)ts.tv_sec;
                    }
                    mem.active = 1;
                    mfd = open(g99_mem_file_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
                    if (mfd >= 0) {
                        (void)write(mfd, &mem, sizeof(mem));
                        close(mfd);
                    }
                }
            }
        }
    }

    G99DeviceProfile prof = g99_detect_profile();
    int use_foz = (prof.type == PROFILE_NATIVE_PORT || prof.type == PROFILE_PC_DXVK ||
                   prof.type == PROFILE_SWITCH_FAST || prof.type == PROFILE_SWITCH_OPENWORLD ||
                   mf.base_preset == 2 || mf.base_preset == 3 || mf.base_preset == 5 ||
                   __atomic_load_n(&g99_ai_promote_foz, __ATOMIC_ACQUIRE));
    if (mf.mod_cache == 1) use_foz = 1;
    else if (mf.mod_cache == 2) use_foz = 0;

    if (use_foz) {
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "4G", 0);
        setenv("MESA_DISK_CACHE_DATABASE", "1", 0);
    } else {
        setenv("MESA_SHADER_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_GLSL_CACHE_MAX_SIZE", "1G", 0);
        setenv("MESA_DISK_CACHE_SINGLE_FILE", "1", 0);
    }

    int disable_afbc = (prof.type == PROFILE_SWITCH_EMU || prof.type == PROFILE_SWITCH_FAST ||
                        prof.type == PROFILE_SWITCH_OPENWORLD || prof.type == PROFILE_XBOX360_XENOS ||
                        prof.type == PROFILE_PS2_EMU || prof.type == PROFILE_PS3_RSX ||
                        mf.base_preset == 1 || mf.base_preset == 6 || mf.base_preset == 7 || mf.base_preset == 8 ||
                        __atomic_load_n(&g99_ai_recover_compat, __ATOMIC_ACQUIRE));
    if (mf.mod_afbc == -1) disable_afbc = 1;
    else if (mf.mod_afbc == 1) disable_afbc = 0;

    if (disable_afbc) setenv("PAN_MESA_DEBUG", "noafbc", 0);
    if (prof.no_error) setenv("MESA_NO_ERROR", "1", 0);
    if (prof.submit_thread) setenv("MESA_VK_ENABLE_SUBMIT_THREAD", "1", 0);
}

__attribute__((destructor))
static void g99_driver_shutdown(void) {
    if (g99_mem_file_path[0] == '\0') return;
    G99AdaptiveMem mem;
    memset(&mem, 0, sizeof(mem));
    int mfd = open(g99_mem_file_path, O_RDONLY);
    if (mfd >= 0) {
        ssize_t r = read(mfd, &mem, sizeof(mem));
        close(mfd);
        if (r == (ssize_t)sizeof(mem) && mem.magic == G99_MEM_MAGIC) {
            struct timespec ts;
            uint32_t elapsed = 60U;
            if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
                elapsed = (uint32_t)ts.tv_sec - mem.start_sec;
            }
            mem.active = 0;
            if (elapsed < 45U) {
                if (mem.stutters < 250) mem.stutters++;
                mem.clean_runs = 0;
            } else if (elapsed >= 60U) {
                if (mem.clean_runs < 250) mem.clean_runs++;
                if (mem.clean_runs >= 2 && mem.crashes > 0) {
                    mem.crashes = 0;
                }
            }
            mfd = open(g99_mem_file_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
            if (mfd >= 0) {
                (void)write(mfd, &mem, sizeof(mem));
                close(mfd);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif

#endif /* G99_AUTO_PROFILE_H */
