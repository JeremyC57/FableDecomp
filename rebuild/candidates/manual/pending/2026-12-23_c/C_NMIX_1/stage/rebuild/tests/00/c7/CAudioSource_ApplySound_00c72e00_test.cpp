// Behaviour test for 0x00C72E00: CSalOpenALVoice::CalcParams(source, time) -- works out the parameters of an OpenAL voice for a tick
// Every state of the voice and the source that the function tests, one combination after the other, and the three ways to alSourcei; the calls with their arguments, the flags that are handed on, the two status words afterwards.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, void* source, __int64 time);
#pragma comment(linker, "/alternatename:@Function@20=?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z")
extern "C" { char g_sal[0x1D8]; void* g_salPointer = g_sal; }
#pragma comment(linker, "/alternatename:?g_pSal@@3PAVCSalPlatform@@A=_g_salPointer")
extern "C" { char g_openAL[0x120]; }
#pragma comment(linker, "/alternatename:?g_OpenAL@@3VCSalOpenAL@@A=_g_openAL")
extern "C" __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
static void Import(const char* name, void* function)                       // the test puts its own function into the import slot of the program
{
    char* base = GetModuleHandleA(0); long* entry = (long*)(base + *(long*)(base + *(long*)(base + 0x3C) + 0x80)); int found = 0;
    for (; entry[3]; entry += 5) for (long *names = (long*)(base + entry[0]), *slots = (long*)(base + entry[4]); *names; ++names, ++slots)
        if (*names > 0 && !strcmp(base + *names + 2, name)) { unsigned long old; CHECK(VirtualProtect(slots, 4, 4, &old)); *slots = (long)function; ++found; }
    CHECK(found == 1);
}
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* module, const char* name);
static char g_self[0x60], g_source[0x80], g_fade[0x18], g_pitch[4], g_loop[1]; static void* g_voiceTable[6]; static void* g_sourceTable[2]; static bool g_is3D, g_isStreamed, g_gain; static bool g_restart; static unsigned long g_flags; static int g_looping; static __int64 g_time;
static void Bad() { CHECK(!"another slot"); }
static bool __fastcall Is3D(void* self) { CHECK(self == g_self); return g_is3D; }
static bool __fastcall IsStreamed(void* source) { CHECK(source == g_source); return g_isStreamed; }
static void __cdecl SourceI(unsigned int voice, int what, int value) { CHECK(voice == 77 && what == 0x1007 && value == g_looping); Log("looping"); }
extern "C" void* __fastcall ALGet(void* openAL, void*, const char* name) { CHECK(openAL == g_openAL && !strcmp(name, "alSourcei")); Log("resolve"); return (void*)SourceI; }
static void* __stdcall SystemGet(void* module, const char* name) { CHECK(module == (void*)0x1234 && !strcmp(name, "alSourcei")); Log("system"); return (void*)SourceI; }
extern "C" unsigned long __fastcall Init(void* self, void*, void* source, void* properties, __int64 time) { CHECK(self == g_self && source == g_source && properties == g_source + 0x14 && time == g_time); Log("init"); return 0x40000; }
extern "C" void __fastcall Decay(void* self, void*, __int64 time, float target) { CHECK(self == g_self && time == g_time && target == 2.5f && (At<long>(self, 0x28) & 0x7E) == 0x20 && !(At<long>(self, 0x2C) & 0x200)); Log("decay"); }
extern "C" bool __fastcall Gain(void* self, void*, void* fade, bool restart, __int64 time) { CHECK(self == g_self && fade == At<void*>(g_source, 0x2C) && restart == g_restart && time == g_time); Log("gain"); return g_gain; }
extern "C" void __fastcall SetPitch(void* self, void*, void* pitch, __int64 time) { CHECK(self == g_self && pitch == At<void*>(g_source, 0x34) && time == g_time); Log("setpitch"); }
extern "C" void __fastcall Pitch(void* self, void*, void* pitch, __int64 time) { CHECK(self == g_self && pitch == g_pitch && time == g_time); Log("pitch"); }
extern "C" void __fastcall Calc3D(void* self, void*, void* source, unsigned int flags) { CHECK(self == g_self && source == (g_isStreamed ? g_source : 0) && flags == g_flags); Log("3D"); }
extern "C" void __fastcall Calc2D(void* self, void*, void* source, unsigned int flags) { CHECK(self == g_self && source == (g_isStreamed ? 0 : g_source) && flags == g_flags); Log("2D"); }
#pragma comment(linker, "/alternatename:?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z=@ALGet@12")
#pragma comment(linker, "/alternatename:?InitializeProperties@CAudioSource@@QAEKPAVCAudioObject@@PBUCAudioSourceProperties@@_J@Z=@Init@24")
#pragma comment(linker, "/alternatename:?StartExponentialFade@CAudioSource@@QAEX_JM@Z=@Decay@20")
#pragma comment(linker, "/alternatename:?UpdateGain@CAudioSource@@QAE_NPBUCFadeParams@@_N_J@Z=@Gain@24")
#pragma comment(linker, "/alternatename:?SetPitchProperties@CAudioSource@@QAEXPBUSPitchProperties@@_J@Z=@SetPitch@20")
#pragma comment(linker, "/alternatename:?ComputePitchScale@CAudioSource@@QAEXPBUSPitchProperties@@_J@Z=@Pitch@20")
#pragma comment(linker, "/alternatename:?CalcParams@CSalOpenAL3DVoice@@QAEXPBVCCoda3DSource@@I@Z=@Calc3D@16")
#pragma comment(linker, "/alternatename:?CalcParams@CSalOpenAL2DVoice@@QAEXPBVCCoda2DSource@@I@Z=@Calc2D@16")
int main()
{
    void* real = (void*)GetProcAddress; Import("GetProcAddress", (void*)SystemGet); int i; for (i = 0; i < 6; ++i) g_voiceTable[i] = (void*)Bad; g_voiceTable[5] = (void*)Is3D; g_sourceTable[0] = (void*)Bad; g_sourceTable[1] = (void*)IsStreamed; At<float>(g_fade, 0x14) = 2.5f; At<int>(g_openAL, 4) = 0x1234;
    static const unsigned long flags[4] = { 0, 1, 8, 0x20 }; static const __int64 release[4] = { 0x500000010i64, 0x500000011i64, 0x4FFFFFFFFi64, 0x600000000i64 }; g_time = 0x500000010i64;
    for (int k = 0; k < 4 * 4 * 4096; ++k) {
        int b = k >> 4; unsigned long own = flags[k & 3], state = (b & 1 ? 1 : 0) | (b & 2 ? 0x40 : 0) | (b & 4 ? 0x20 : 0) | 0x1000, word = (b & 8 ? 0x200 : 0) | 0x4000; bool fade = (b & 16) != 0, pitch = (b & 32) != 0, forced = (b & 64) != 0, idle = (b & 128) != 0, loop = (b & 1024) != 0, bit = (b & 2048) != 0; g_gain = (b & 256) != 0; g_is3D = (b & 512) != 0; g_isStreamed = (k >> 2 & 1) != 0;
        int way = k % 3; At<void*>(g_openAL, 0x5C) = way ? 0 : (void*)SourceI; At<bool>(g_openAL, 0x104) = way == 1; At<long>(g_openAL, 0x108) = forced ? 0x10001 : 0; At<unsigned int>(g_sal, 0x54) = idle ? 0 : 1;
        At<void*>(g_self, 0) = g_voiceTable; At<__int64>(g_self, 0x20) = release[k >> 2 & 3]; At<long>(g_self, 0x28) = state; At<long>(g_self, 0x2C) = word; At<int>(g_self, 0x58) = 77;
        At<void*>(g_source, 0) = g_sourceTable; At<long>(g_source, 0x10) = bit ? 0x100 : 0xFE00; At<long>(g_source, 0x14) = own; At<void*>(g_source, 0x2C) = fade ? g_fade : 0; At<void*>(g_source, 0x34) = pitch ? g_pitch : 0; At<void*>(g_source, 0x78) = loop ? g_loop : 0; g_looping = loop && bit;
        char text[128]; text[0] = 0; bool first = (state & 1) != 0; g_flags = first ? 0x40000 : own; if (first) strcat(text, "init "); if (forced) g_flags |= 0x10001; if (g_flags & 1) strcat(text, way == 0 ? "looping " : way == 1 ? "resolve looping " : "system looping ");
        if ((word & 0x200) && release[k >> 2 & 3] <= g_time) { word &= ~0x200UL; state &= ~0x5EUL; if (fade && !(state & 0x20)) { state |= 0x20; strcat(text, "decay "); } }
        unsigned long before = g_flags, after = g_flags; if (!(state & 0x40)) { strcat(text, "gain "); if (g_gain) after |= 8; } if ((after & 0x20) && !first) strcat(text, "setpitch "); if (pitch) { strcat(text, "pitch "); after |= 0x20; } if (after || !idle) strcat(text, g_is3D ? "3D " : "2D ");
        g_restart = (before & 8) != 0; g_flags = after; Function(g_self, 0, g_source, g_time); EXPECT(text); CHECK(At<unsigned long>(g_self, 0x28) == (state & ~1UL) && At<unsigned long>(g_self, 0x2C) == word); if (g_fails > 5) break;
    }
    Import("GetProcAddress", real);                                        // the library asks for it when the program ends
    printf(g_fails ? "00c72e00_TEST FAIL\n" : "00c72e00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
