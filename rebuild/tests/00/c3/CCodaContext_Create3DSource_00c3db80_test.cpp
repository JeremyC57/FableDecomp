// Behaviour test for 0x00C3DB80 CCodaContext::Create3DSource: links the row's object. A place of the list is used, or with -1 a new block; the first error goes to CODA_Error and to the callback of CODA. Abilities that neither kind of 3D voice has are refused first (-8).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCoda2DSource@@QAE@XZ=@Source2D@4")
#pragma comment(linker, "/alternatename:??0CCodaEAX@@QAE@_N@Z=@Eax@12")
#pragma comment(linker, "/alternatename:??0CCodaObject@@QAE@XZ=@Object@4")
#pragma comment(linker, "/alternatename:??0CCodaSource@@QAE@XZ=@Source@4")
#pragma comment(linker, "/alternatename:??1CCoda2DSource@@UAE@XZ=@Gone@4")
#pragma comment(linker, "/alternatename:??1CCoda3DSource@@UAE@XZ=@Gone@4")
#pragma comment(linker, "/alternatename:??1CCodaEnvironment@@UAE@XZ=@Gone@4")
#pragma comment(linker, "/alternatename:??1CCodaListener@@UAE@XZ=@Gone@4")
#pragma comment(linker, "/alternatename:?Add@CCodaObjectList@@QAEXPAVCCodaObject@@@Z=@AddTo@12")
#pragma comment(linker, "/alternatename:?AllocateVoice@CCoda3DSource@@MAEHPBVCSalBuffer@@PAPAVCSalVoice@@@Z=_Never")
#pragma comment(linker, "/alternatename:?CODA@@3VCCodaContext@@A=_g_coda")
#pragma comment(linker, "/alternatename:?CODA_Error@@3HA=_g_error")
#pragma comment(linker, "/alternatename:?Create@CCoda3DSource@@UAE_NI@Z=@MakeSource@12")
#pragma comment(linker, "/alternatename:?Create@CCodaEAX@@QAEHXZ=@MakeOther@4")
#pragma comment(linker, "/alternatename:?Create@CCodaEnvironment@@QAEHXZ=@MakeOther@4")
#pragma comment(linker, "/alternatename:?Create@CCodaListener@@QAE_NXZ=@MakeListener@4")
#pragma comment(linker, "/alternatename:?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z=_Sal")
#pragma comment(linker, "/alternatename:?CreateStatic@CCodaObjectList@@QAEXPAVCCodaObject@@II@Z=@Static@20")
#pragma comment(linker, "/alternatename:?GetEffectiveGain@CCoda3DSource@@UBEMXZ=_Never")
#pragma comment(linker, "/alternatename:?GetFree@CCodaObjectList@@QBEPAVCCodaObject@@XZ=@GetFree@4")
#pragma comment(linker, "/alternatename:?HasEAXHardwareSupport@CSalPlatform@@QBE_NXZ=@HasEax@4")
#pragma comment(linker, "/alternatename:?Is3D@CCoda3DSource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsCreated@CCodaSource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Release@CCodaEAX@@QAEXXZ=@Loose@4")
#pragma comment(linker, "/alternatename:?Release@CCodaSource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ReleaseEnvironment@CCodaContext@@QAEXPAVCCodaEnvironment@@@Z=@Drop@12")
#pragma comment(linker, "/alternatename:?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z=@Drop@12")
#pragma comment(linker, "/alternatename:?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z=@Drop@12")
#pragma comment(linker, "/alternatename:?RemoveFree@CCodaObjectList@@QAEXXZ=@RemoveFree@4")
#pragma comment(linker, "/alternatename:?SetEQFilter@CCoda3DSource@@UAEXPBU_CEQFILTER@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetLPFilter@CCoda3DSource@@UAEXPBU_CLPFILTER@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetOutputConfig@CSalPlatform@@QAEHW4COUTPUTCONFIG@@H@Z=@Config@16")
#pragma comment(linker, "/alternatename:?SetValidSpeakers@CCodaContext@@AAEXW4COUTPUTCONFIG@@@Z=@Valid@12")
#pragma comment(linker, "/alternatename:?g_SalCaps@@3U_CCAPS@@A=_g_caps")
#pragma comment(linker, "/alternatename:_CodaFree=_Give")
#pragma comment(linker, "/alternatename:_CodaMalloc=_Take")
#pragma comment(linker, "/alternatename:@Row@12=?Create3DSource@CCodaContext@@QAEPAVCCoda3DSource@@I@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
extern "C" { int g_error; char g_coda[0x100]; unsigned long g_caps[0x40]; }
static char g_log[256], g_want[256], g_context[0x100], g_platform[16]; static int g_logs, g_wants; static void Log(char c) { if (g_logs < 255) g_log[g_logs++] = c; g_log[g_logs] = 0; } static void Want(char c) { g_want[g_wants++] = c; g_want[g_wants] = 0; }
static double g_room[1024]; static char *g_new, *g_top; static size_t g_size; static bool g_full, g_array, g_fails, g_is3D; static int g_born, g_break, g_told, g_list; static unsigned long g_asked; static void *g_free, *g_added, *g_item[4]; static int* g_nowhere;   // g_break: the n-th constructor ends with a fault
static int g_counts[4], g_stage; static const size_t g_sizes[4] = { 0x1BC, 0x1DC, 0x4C, 0x80 };                                                // Create: the four arrays
static void Reset() { g_logs = g_wants = g_born = g_break = g_told = g_stage = 0; g_log[0] = g_want[0] = 0; g_full = g_array = g_fails = false; g_added = &g_logs; g_new = g_top = (char*)g_room + 8; memset(g_room, 0x5A, sizeof g_room); memset(g_context, 0x44, sizeof g_context); At<void*>(g_context, 4) = g_platform; }
static void Next() { while (g_stage < 4 && g_counts[g_stage] <= 0) ++g_stage; }
extern "C" void* __cdecl Take(size_t size) { Log('N'); if (g_array) { Next(); g_size = g_sizes[g_stage & 3]; g_born = 0; WANT(size == g_size * g_counts[g_stage & 3] + 4); } else WANT(size == g_size); if (g_full) return 0; g_new = g_top; g_top += (size + 15) & ~15u; return g_new; }
extern "C" void __cdecl Give(void* p) { Log('F'); WANT(p == g_new); }
static void* Born(char* self, char what) { Log(what); WANT(self == (g_array ? g_new + 4 + g_size * g_born : g_new)); if (++g_born == g_break) *g_nowhere = 1; memset(self, 0x33, g_size); return self; }
extern "C" void* __fastcall Object(char* self) { return Born(self, 'o'); }
extern "C" void* __fastcall Source(char* self) { return Born(self, 's'); }
static bool __fastcall Is3D(const void* self) { Log('I'); WANT(self == g_item); return g_is3D; }
extern "C" bool __fastcall MakeSource(void* self, int, unsigned long caps) { Log('C'); WANT((self == g_item || self == g_new) && caps == g_asked); return !g_fails; }
static void* __fastcall Delete(void* self, int, unsigned int flag) { Log('D'); WANT(self == g_new && flag == 1); return self; }
static void* const g_table[8] = { (void*)Delete, (void*)Is3D, (void*)Never, (void*)MakeSource, (void*)Never, (void*)Never, (void*)Never, (void*)Never };
extern "C" void* __fastcall Source2D(char* self) { Born(self, '2'); At<void* const*>(self, 0) = g_table; return self; }
extern "C" void* __fastcall Eax(char* self, int, unsigned long hardware) { WANT((hardware & 0xff) == (unsigned long)g_is3D); Born(self, 'e'); At<void* const*>(self, 0) = g_table; return self; }
extern "C" bool __fastcall HasEax(const void* self) { Log('H'); WANT(self == g_platform); return g_is3D; }
extern "C" void* __fastcall GetFree(const void* list) { Log('G'); WANT(list == g_context + g_list); return g_free; }
extern "C" void __fastcall RemoveFree(void* list) { Log('R'); WANT(list == g_context + g_list); }
extern "C" void __fastcall AddTo(void* list, int, void* what) { Log('A'); WANT(list == g_context + g_list); g_added = what; }
extern "C" void __fastcall Static(void* list, int, void* objects, unsigned int size, unsigned int count) { static const int lists[4] = { 0x1C, 0x30, 0x44, 0x58 }; Log('S'); WANT(list == g_context + lists[g_stage & 3] && objects == g_new + 4 && size == g_size && (int)count == g_counts[g_stage & 3] && At<int>(g_new, 0) == (int)count && At<void*>(g_context, 8 + 4 * g_stage) == objects); ++g_stage; }
extern "C" void __fastcall Drop(void* context, int, void* what) { Log('X'); WANT(context == g_context && (what == g_item || what == g_new)); }
extern "C" bool __fastcall MakeListener(void* self) { Log('C'); WANT(self == g_item || self == g_new); return !g_fails; }
extern "C" int __fastcall MakeOther(void* self) { Log('C'); WANT(self == g_item || self == g_new); return g_fails ? -5 : 0; }
extern "C" void __fastcall Loose(void* self) { Log('L'); WANT(self == g_new); }
extern "C" int __fastcall Config(void* self, int, int config, int separation) { Log('P'); WANT(self == g_platform && config == 3 && separation == 77); return g_fails ? -5 : 0; }
extern "C" void __fastcall Valid(void* self, int, int config) { Log('V'); WANT(self == g_context && config == 3); }
extern "C" int __cdecl Sal(const void* resources, const void* platform, void** out) { Log('P'); WANT(resources == g_free && platform == g_platform + 1 && (void*)out == g_context + 4); *out = g_platform + 2; return g_fails ? -5 : 0; }
extern "C" void __fastcall Gone(void* self) { Log('~'); --g_born; WANT(self == g_new + 4 + g_size * (g_born - 1)); }
static void __stdcall Tell(int error) { Log('T'); g_told = error; WANT(g_error == error); }
static void __stdcall NotThis(int) { WANT(!"the callback of this context, not that of CODA"); }
static int g_wantError, g_wantTold; static void Errors(int mode) { g_error = mode & 1 ? 7 : 0; g_wantError = g_error; g_wantTold = 0; memset(g_coda, 0x22, sizeof g_coda); At<void*>(g_coda, 0x7C) = mode & 2 ? (void*)Tell : 0; At<void*>(g_context, 0x7C) = (void*)NotThis; }
static void WantError(int error) { if (g_wantError) return; g_wantError = error; if (At<void*>(g_coda, 0x7C)) { Want('T'); g_wantTold = error; } }
static bool AsWanted() { return strcmp(g_log, g_want) == 0 && g_error == g_wantError && g_told == g_wantTold; }
static void All(int count, int list, size_t size, const char* built, int kind, void* (*row)())                                            // kind: 2, 3 a source; 1 an environment; 0 a listener
{
    static const int places[5] = { 1, 0x7FFFFFFF, -1, 0, -2 }; g_list = list; g_size = size;
    for (int p = 0; p < 5; ++p) for (int mode = 0; mode < 64; ++mode) {
        Reset(); Errors(mode); g_free = mode & 4 ? g_item : 0; g_item[0] = (void*)g_table; g_is3D = (mode & 8) != 0; g_fails = (mode & 16) != 0; g_full = (mode & 32) != 0; At<int>(g_context, count) = places[p]; void* item = 0;
        if (places[p] > 0) { Want('G'); item = g_free; if (kind > 1) { if (!item) WantError(-9); else { Want('I'); if (g_is3D != (kind == 3)) item = 0; } } } else if (places[p] == -1) { Want('N'); if (!g_full) { Want(*built); item = (char*)g_room + 8; } } else WantError(-9);
        bool have = item != 0; if (have) { Want('C'); if (g_fails) { if (kind == 1) WantError(-5); Want('X'); item = 0; } if (places[p] > 0) Want('R'); Want('A'); }
        WANT(row() == item); WANT(AsWanted()); WANT(g_added == (have ? item : &g_logs)); if (g_bad) return;
    }
    Reset(); Errors(2); At<int>(g_context, count) = -1; g_break = 1; int caught = 0; __try { row(); } __except (1) { ++caught; } Want('N'); Want(*built); Want('F'); WANT(caught == 1 && AsWanted());       // the constructor fails: the block goes back
    Reset(); Errors(2); At<int>(g_context, count) = -1; row();                                                                                // what the new one looks like
}
extern "C" void* __fastcall Row(void* self, int, unsigned int caps);
static void* Call() { return Row(g_context, 0, g_asked); }
int main()
{
    g_caps[20] = 0x5; g_caps[8] = 0x12;
    for (g_asked = 0; g_asked < 64; ++g_asked) if (g_asked & ~0x17ul) for (int mode = 0; mode < 4; ++mode) { Reset(); Errors(mode); At<int>(g_context, 0x70) = -1; WantError(-8); WANT(Call() == 0 && AsWanted()); }
    for (g_asked = 0; g_asked < 64; ++g_asked) if (!(g_asked & ~0x17ul)) { All(0x70, 0x30, 0x1DC, "s", 3, Call); WANT(At<unsigned long>(g_new, 0) != 0x33333333); for (int i = 4; i < 0x1DC; ++i) WANT(g_new[i] == 0x33); if (g_bad) break; }
    printf(g_bad ? "00c3db80_TEST FAIL\n" : "00c3db80_TEST PASS\n");
    return g_bad ? 1 : 0;
}
