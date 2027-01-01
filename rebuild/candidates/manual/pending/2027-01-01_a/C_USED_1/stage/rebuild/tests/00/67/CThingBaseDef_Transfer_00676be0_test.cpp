// Behaviour test for 0x00676BE0: CThingBaseDef::Transfer
// The row's own object runs. Every mode: the component set, the twenty named bits in order with their defaults, then the eleven plain members. Mode 3 writes them, mode 2 reads them out of a stream whose
// chunks end anywhere, modes 0, 1 and 4 leave them alone. The object's copies of Transfer<T>(T&) do the same one by one. Every byte of the definition that is not a transferred member stays.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
struct Flag { const char* Name; int Offset, Bit; bool Default; };
static const Flag g_flags[20] = {
    { "AvailableInEditor", 0x41, 0, true }, { "GameStatePersisted", 0x42, 1, false }, { "LevelLess", 0x41, 3, false }, { "IsDrawable", 0x41, 4, false }, { "AlwaysFrameUpdate", 0x41, 1, true },
    { "InMapSearches", 0x41, 7, true }, { "StartKillLocked", 0x41, 2, false }, { "IsLoadableGlobal", 0x42, 0, false }, { "CanComeBetweenCameraAndObservedThing", 0x42, 2, true }, { "IsVulnerableToMelee", 0x42, 5, false },
    { "Damageable", 0x42, 6, false }, { "ForceNoSerialise", 0x41, 6, false }, { "DrawWeaponTrails", 0x42, 3, true }, { "DrawProjectileWeaponTrails", 0x42, 4, true }, { "AlwaysIncludeInObjectStrikeScans", 0x42, 7, false },
    { "DisableOcclusionTesting", 0x43, 0, false }, { "DrawAfterWater", 0x43, 1, false }, { "ForceRenderedLastFrameOverride", 0x43, 2, false }, { "AddToComboMultiplierOnHit", 0x43, 3, false }, { "GiveHeroStatChangesOnBeingHit", 0x43, 4, false } };
static const char g_kinds[] = "LFLFFFFFFDD";                                                   // the members from +0x44 on: long, float, definition string
static char g_def[0x80], g_before[0x80], g_context[0x30], g_log[4096]; static int g_out, g_keys, g_named, g_frees; static bool g_new[20];
static void Say(const char* kind, unsigned long bits) { sprintf(g_log + strlen(g_log), "%s%08lX ", kind, bits); }
static unsigned long Bits(const void* p) { unsigned long v; memcpy(&v, p, 4); return v; }
// the stream: position +4, current pointer +0xC, size +0x10, bytes left of the chunk +0x14
static char g_bytes[256], g_stream[0x1C]; static int g_length, g_chunk, g_refills;
static void Take(char* to, int n) { long& position = At<long>(g_stream, 4); memcpy(to, g_bytes + position, n); position += n; At<char*>(g_stream, 0xC) = g_bytes + position; long& left = At<long>(g_stream, 0x14); left -= n; if (left <= 0) left = g_chunk; }
extern "C" void __fastcall Overflow(char* s, void*, char* to, long n) { CHECK(s == g_stream && n >= At<long>(s, 0x14)); ++g_refills; Take(to, n); }
extern "C" void __fastcall Check(void* c, void*, const char* name) { CHECK(c == g_context && name[0] == 0); ++g_keys; Say("K", 0); }
class CPersistContext { public: template<class T> void Transfer(const char* name, T& value, const T& start); };
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& start)
{
    CHECK((char*)this == g_context && g_named < 20); if (g_named >= 20) return; const Flag& f = g_flags[g_named];
    CHECK(!strcmp(name, f.Name) && start == f.Default && value == (((unsigned char)g_before[f.Offset] >> f.Bit & 1) != 0)); value = g_new[g_named++]; Say("B", 0);
}
extern "C" void __fastcall WriteLong(void* out, void*, long v) { CHECK(out == &g_out); Say("L", (unsigned long)v); }
extern "C" void __fastcall WriteFloat(void* out, void*, float v) { CHECK(out == &g_out); Say("F", Bits(&v)); }
extern "C" void __fastcall ReadString(void* self, void*, char* s) { CHECK(s == g_stream); Take((char*)self, 4); }
extern "C" void __fastcall ReadSet(void* self, void*, char* s) { CHECK(s == g_stream); Take((char*)self, 8); }
extern "C" void __fastcall WriteSet(void* self, void*, void* out) { CHECK(out == &g_out); Say("S", Bits(self)); }
void __cdecl operator delete[](void* p) { CHECK(p == 0); ++g_frees; }                          // only the set of the default value, which holds nothing
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@Check@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=@WriteFloat@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z=@ReadString@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CThingComponentSet@@QAEXAAVCMemoryDataInputStream@@@Z=@ReadSet@12")
#pragma comment(linker, "/alternatename:?TransferBinaryOut@CThingComponentSet@@QBEXAAVCDataOutputStream@@@Z=@WriteSet@12")
extern "C" void __fastcall Function(char* self, void*, char* context);
extern "C" void __fastcall OneLong(char* context, void*, void* value);
extern "C" void __fastcall OneFloat(char* context, void*, void* value);
extern "C" void __fastcall OneString(char* context, void*, void* value);
extern "C" void __fastcall OneSet(char* context, void*, void* value);
#pragma comment(linker, "/alternatename:@Function@12=?Transfer@CThingBaseDef@@UAEXAAVCPersistContext@@@Z")
#pragma comment(linker, "/alternatename:@OneLong@12=??$Transfer@J@CPersistContext@@QAEXAAJ@Z")
#pragma comment(linker, "/alternatename:@OneFloat@12=??$Transfer@M@CPersistContext@@QAEXAAM@Z")
#pragma comment(linker, "/alternatename:@OneString@12=??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z")
#pragma comment(linker, "/alternatename:@OneSet@12=??$Transfer@VCThingComponentSet@@@CPersistContext@@QAEXAAVCThingComponentSet@@@Z")
static void Fill(char* p, int n) { for (int i = 0; i < n; ++i) p[i] = (char)Random(256); }
static float Number() { return (Random(2000) - 1000) / 8.0f; }
static void Start(int mode, int chunk)
{
    memset(g_context, 0x5B, sizeof g_context); At<long>(g_context, 0x18) = mode; At<void*>(g_context, 0x24) = mode == 2 ? g_stream : 0; At<void*>(g_context, 0x28) = mode == 3 ? &g_out : 0;
    memset(g_stream, 0, sizeof g_stream); g_chunk = chunk; At<char*>(g_stream, 0xC) = g_bytes; At<long>(g_stream, 0x10) = sizeof g_bytes; At<long>(g_stream, 0x14) = chunk; g_log[0] = 0; g_keys = g_named = g_frees = g_refills = 0;
    Fill(g_bytes, sizeof g_bytes); for (int i = 0; i < 11; ++i) if (g_kinds[i] == 'F') { float v = Number(); memcpy(g_bytes + 8 + 4 * i, &v, 4); }
}
static void Whole(int mode, int chunk)
{
    int i; Start(mode, chunk); Fill(g_def, sizeof g_def); for (i = 0; i < 11; ++i) if (g_kinds[i] == 'F') At<float>(g_def, 0x44 + 4 * i) = Number(); memcpy(g_before, g_def, sizeof g_def); for (i = 0; i < 20; ++i) g_new[i] = Random(2) != 0;
    char want[0x80], text[4096]; memcpy(want, g_def, sizeof want); strcpy(text, "K00000000 "); if (mode == 3) sprintf(text + strlen(text), "S%08lX ", Bits(g_def + 0x39)); if (mode == 2) memcpy(want + 0x39, g_bytes, 8);
    for (i = 0; i < 20; ++i) { char& b = want[g_flags[i].Offset]; b = (char)((b & ~(1 << g_flags[i].Bit)) | (g_new[i] << g_flags[i].Bit)); strcat(text, "B00000000 "); }
    for (i = 0; i < 11; ++i) { strcat(text, "K00000000 "); if (mode == 3) sprintf(text + strlen(text), "%c%08lX ", g_kinds[i] == 'F' ? 'F' : 'L', Bits(g_def + 0x44 + 4 * i)); }
    if (mode == 2) { memcpy(want + 0x44, g_bytes + 8, 44); for (i = 0; i < 20; ++i) { char& b = want[g_flags[i].Offset]; CHECK(((b >> g_flags[i].Bit) & 1) == g_new[i]); } }
    Function(g_def, 0, g_context); CHECK(!strcmp(g_log, text)); CHECK(!memcmp(g_def, want, sizeof want)); CHECK(g_keys == 12 && g_named == 20 && g_frees == 1); CHECK(At<long>(g_stream, 4) == (mode == 2 ? 52 : 0)); if (mode == 2 && chunk < 4) CHECK(g_refills == 9);
}
static void One(int kind, int mode, int chunk)
{
    static void (__fastcall* const run[4])(char*, void*, void*) = { OneLong, OneFloat, OneString, OneSet }; int size = kind == 3 ? 8 : 4; char value[16], want[16], text[64];
    Start(mode, chunk); Fill(value, 16); float v = Number(); if (kind == 1) { memcpy(value + 4, &v, 4); v = Number(); memcpy(g_bytes, &v, 4); } memcpy(want, value, 16); if (mode == 2) memcpy(want + 4, g_bytes, size); strcpy(text, "K00000000 "); if (mode == 3) sprintf(text + 10, "%c%08lX ", "LFLS"[kind], Bits(value + 4));
    run[kind](g_context, 0, value + 4); CHECK(!strcmp(g_log, text)); CHECK(!memcmp(value, want, 16)); CHECK(g_keys == 1 && g_named == 0 && g_frees == (kind == 3) && At<long>(g_stream, 4) == (mode == 2 ? size : 0));
}
int main()
{
    for (int round = 0; round < 40; ++round) for (int mode = 0; mode < 5; ++mode) for (int chunk = 1; chunk < 60; chunk += chunk < 9 ? 1 : 17) { Whole(mode, chunk); for (int kind = 0; kind < 4; ++kind) One(kind, mode, chunk); }
    printf(g_fails ? "00676be0_TEST FAIL\n" : "00676be0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
