// Behaviour test for 0x00C52E40: CSalCpuInfo::Initialize() -- asks the processor for its name, features and cache and keeps the answers
// On the processor the test runs on: the answers are compared with those of the shared CPUID blocks, the cache table of an Intel processor included; the registers; the other vendors are not reached.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "libpk/CpuIdentify.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:@__security_check_cookie@4=_Unused")
#pragma comment(linker, "/alternatename:___security_cookie=_Unused")
#pragma comment(linker, "/alternatename:__alldiv=_Unused")
extern "C" { __declspec(dllimport) void* __stdcall GetCurrentThread(); __declspec(dllimport) void* __stdcall GetCurrentProcess(); __declspec(dllimport) int __stdcall GetProcessAffinityMask(void*, unsigned long*, unsigned long*); __declspec(dllimport) unsigned long __stdcall SetThreadAffinityMask(void*, unsigned long); }
extern "C" void __cdecl CFunction();
#pragma comment(linker, "/alternatename:_CFunction=?Initialize@CSalCpuInfo@@CAXXZ")
extern "C" { unsigned char g_ready, g_sse, g_sse2, g_mmx, g_cmov, g_fxsr, g_fpu, g_3dnow; unsigned int g_features, g_speed, g_cache, g_count; const char* g_maker; const char* g_model; char g_name[48]; }
#pragma comment(linker, "/alternatename:?m_bInitialized@CSalCpuInfo@@0_NA=_g_ready")
#pragma comment(linker, "/alternatename:?m_bHasSSE@CSalCpuInfo@@0_NA=_g_sse")
#pragma comment(linker, "/alternatename:?m_bHasSSE2@CSalCpuInfo@@0_NA=_g_sse2")
#pragma comment(linker, "/alternatename:?m_bHasMMX@CSalCpuInfo@@0_NA=_g_mmx")
#pragma comment(linker, "/alternatename:?m_bHasCMOV@CSalCpuInfo@@0_NA=_g_cmov")
#pragma comment(linker, "/alternatename:?m_bHasFXSR@CSalCpuInfo@@0_NA=_g_fxsr")
#pragma comment(linker, "/alternatename:?m_bHasFPU@CSalCpuInfo@@0_NA=_g_fpu")
#pragma comment(linker, "/alternatename:?m_bHas3DNow@CSalCpuInfo@@0_NA=_g_3dnow")
#pragma comment(linker, "/alternatename:?m_features@CSalCpuInfo@@0IA=_g_features")
#pragma comment(linker, "/alternatename:?m_speed@CSalCpuInfo@@0IA=_g_speed")
#pragma comment(linker, "/alternatename:?m_l2CacheSize@CSalCpuInfo@@0IA=_g_cache")
#pragma comment(linker, "/alternatename:?m_logicalProcessors@CSalCpuInfo@@0IA=_g_count")
#pragma comment(linker, "/alternatename:?m_maker@CSalCpuInfo@@0PBDB=_g_maker")
#pragma comment(linker, "/alternatename:?m_model@CSalCpuInfo@@0PBDB=_g_model")
#pragma comment(linker, "/alternatename:?m_name@CSalCpuInfo@@0PADA=_g_name")
static int g_asked; static unsigned long g_info[13];
extern "C" const char* __fastcall Intel(const void* info) { memcpy(g_info, info, 52); g_asked = 1; return "model1"; }
extern "C" const char* __fastcall Amd(const void* info) { memcpy(g_info, info, 52); g_asked = 2; return "model2"; }
extern "C" const char* __fastcall Cyrix(const void* info) { memcpy(g_info, info, 52); g_asked = 3; return "model3"; }
extern "C" const char* __fastcall Centaur(const void* info) { memcpy(g_info, info, 52); g_asked = 4; return "model4"; }
#pragma comment(linker, "/alternatename:?GetIntelModelName@CCpuInfo@@QBEPBDXZ=@Intel@4")
#pragma comment(linker, "/alternatename:?GetAMDModelName@CCpuInfo@@QBEPBDXZ=@Amd@4")
#pragma comment(linker, "/alternatename:?GetCyrixModelName@CCpuInfo@@QBEPBDXZ=@Cyrix@4")
#pragma comment(linker, "/alternatename:?GetCentaurModelName@CCpuInfo@@QBEPBDXZ=@Centaur@4")
extern "C" unsigned __int64 __cdecl Frequency() { return 2394000000ui64; }
extern "C" long __cdecl Round(long mhz) { CHECK(mhz == 2394); return 2400; }
#pragma comment(linker, "/alternatename:?MeasureCpuFrequency@@YA_KXZ=_Frequency")
#pragma comment(linker, "/alternatename:?RoundCpuSpeed@@YAJJ@Z=_Round")
// three values that the compiler holds in registers over the call: a function that does not give back the registers or the stack spoils them
extern "C" { long g_held[3] = { 0x1234567, 0x2345678, 0x3456789 }; }
#pragma optimize("gty", on)
static __declspec(noinline) bool Kept() { long x = g_held[0], y = g_held[1], z = g_held[2]; (FillStack(), CFunction)(); return x == g_held[0] && y == g_held[1] && z == g_held[2]; }
#pragma optimize("", on)
int main()
{
    unsigned long top = 0, features = 0, stepping = 0, brand = 0, count = 0, model = 0, family = 0, processor = 0, extended = 0, more = 0, cache = 0, signature = 0, serialLow = 0, serialMiddle = 0; char vendor[13]; unsigned char descriptors[16]; static char name[48];
    LIBPK_CPUID_VENDOR(top, vendor);
    LIBPK_CPUID_SIGNATURE(features, stepping, brand, count, model, family, processor);
    LIBPK_CPUID_EXTENDED_MAX(extended);
    if (extended >= 0x80000001) {
        LIBPK_CPUID_EXTENDED_FEATURES(more);
    }
    if (extended >= 0x80000004) {
        LIBPK_CPUID_BRAND(name);
    }
    vendor[12] = 0; int kind = !strcmp(vendor, "GenuineIntel") ? 1 : !strcmp(vendor, "AuthenticAMD") ? 2 : 0; if (kind == 2 && extended >= 0x80000006) {
        LIBPK_CPUID_AMD_L2(cache);
    }
    if (kind == 1 && top > 1) {                                                      // the first descriptor byte from 0x40 on tells the second-level cache: 0x40 none, 0x41 128 KB, 0x42 256 KB ..
        LIBPK_CPUID_CACHE_DESCRIPTORS(descriptors);
        for (int i = 1; i < 16; ++i) if (descriptors[i] >= 0x40) { cache = descriptors[i] == 0x40 ? 0 : 0x80UL << ((descriptors[i] & 15) - 1); break; }
    }
    if (kind == 1 && top > 2) {
        LIBPK_CPUID_SERIAL(signature, serialLow, serialMiddle);
    }
    for (int k = 0; k < 2; ++k) {
        g_fill = k ? 0 : 0x5A; unsigned long processors, all; GetProcessAffinityMask(GetCurrentProcess(), &processors, &all); unsigned long one = 1; if (k) { one = 0x80000000; while (!(processors & one)) one >>= 1; } SetThreadAffinityMask(GetCurrentThread(), processors & one ? one : processors);    // the last processor: its number stands above the count of leaf 1
        memset(g_name, 0x5A, sizeof g_name); g_ready = g_sse = g_sse2 = g_mmx = g_cmov = g_fxsr = g_fpu = g_3dnow = k != 0; g_features = g_speed = g_cache = g_count = 0x5A5A; g_asked = 0; CHECK(Kept());
        CHECK(g_ready == 1 && g_features == features && g_count == count && g_speed == 2400 && (features & 0x10)); CHECK(g_cmov == ((features >> 15) & 1) && g_mmx == ((features >> 23) & 1) && g_fxsr == ((features >> 24) & 1) && g_sse == ((features >> 25) & 1) && g_sse2 == ((features >> 26) & 1) && g_fpu == (features & 1) && g_3dnow == (more >> 31) && g_cache == cache);
        const char* text = name; while (*text == ' ') ++text; CHECK(!strcmp(g_name, extended >= 0x80000004 ? text : "")); CHECK(g_asked == kind && !strcmp(g_maker, kind == 1 ? "Intel" : kind == 2 ? "AMD" : "<unknown>") && !strcmp(g_model, kind == 1 ? "model1" : kind == 2 ? "model2" : "<unknown>"));
        if (kind) CHECK(g_info[0] == (unsigned long)kind && g_info[1] == family && g_info[2] == stepping && g_info[3] == model && g_info[4] == brand && g_info[5] == processor && g_info[6] == features && g_info[7] == more && g_info[8] == count && g_info[9] == signature && g_info[10] == serialMiddle && g_info[11] == serialLow && g_info[12] == cache);
        printf("vendor %s, second-level cache %u KB\n", vendor, g_cache);
    }
    printf(g_fails ? "00c52e40_TEST FAIL\n" : "00c52e40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
