// Behaviour test for 0x00AAC5E0: CSoundEmitterLH::GetActiveSampleInfo(const CASoundBank& bank, long sample, std::vector<CActiveSoundInfo>& infos) const -- when the sound system is up: append a CActiveSoundInfo {sample, bank, start time} for every active sound of this emitter playing that sample of that bank
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CBaseClass.h"
class CASoundBank;
class CActiveSoundInfo : public CBaseClass { public: void* Raw[3]; };
class CSoundEmitterLH { public: virtual void GetActiveSampleInfo(const CASoundBank& bank, long sample, std::vector<CActiveSoundInfo>& infos) const; };     // as engine/CSoundEmitterLH.h, only the function of this row
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
static void* g_infos; static const void* g_bank;
// Stand-ins.
CBaseClass::CBaseClass() { strcat(g_log, "base "); }
CBaseClass::~CBaseClass() { strcat(g_log, "end "); }
template<> void std::vector<CActiveSoundInfo>::push_back(const CActiveSoundInfo& info) { CHECK(this == g_infos && At<const void*>((void*)&info, 8) == g_bank); sprintf(g_log + strlen(g_log), "add %ld %.1f ", At<long>((void*)&info, 4), At<float>((void*)&info, 0xC)); }

static void Test()
{
    static char manager[0x80], sounds[5][0x24], banks[2][4]; static void* nodes[6][3]; typedef std::vector<CActiveSoundInfo> Infos; Infos infos; g_infos = &infos;
    static const int bank[5] = { 0, 1, 0, 0, 0 }; static const long sample[5] = { 7, 7, 8, 7, -7 };
    for (int i = 0; i < 5; ++i) { At<char*>(sounds[i], 0xC) = banks[bank[i]]; At<float>(sounds[i], 0x10) = 1.5f + i; At<long>(sounds[i], 0x18) = sample[i]; nodes[i + 1][2] = sounds[i]; }
    for (int k = 0; k < 6; ++k) { nodes[k][0] = nodes[(k + 1) % 6]; nodes[k][1] = nodes[(k + 5) % 6]; }                    // a ring: the end node, then five sounds
    static void* none[3] = { none, none, 0 }; char* memory = Memory(0xAB); At<char*>(memory, 4) = manager; const CSoundEmitterLH* emitter = (CSoundEmitterLH*)memory; const CASoundBank* a = (CASoundBank*)banks[0]; const CASoundBank* b = (CASoundBank*)banks[1];
    At<void*>(manager, 0x40) = 0; At<void*>(memory, 0x14) = nodes[0]; emitter->CSoundEmitterLH::GetActiveSampleInfo(*a, 7, infos); EXPECT("");   // no sound system
    At<void*>(manager, 0x40) = g_blob; At<void*>(memory, 0x14) = none; emitter->CSoundEmitterLH::GetActiveSampleInfo(*a, 7, infos); EXPECT("");   // no sound
    At<void*>(memory, 0x14) = nodes[0]; g_bank = a; emitter->CSoundEmitterLH::GetActiveSampleInfo(*a, 7, infos); EXPECT("base add 7 1.5 end base add 7 4.5 end ");
    g_bank = b; emitter->CSoundEmitterLH::GetActiveSampleInfo(*b, 7, infos); EXPECT("base add 7 2.5 end ");
    emitter->CSoundEmitterLH::GetActiveSampleInfo(*b, 8, infos); EXPECT("");       // the bank fits, the sample does not
}

int main()
{
    Test();
    printf(g_fails ? "00aac5e0_TEST FAIL\n" : "00aac5e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
