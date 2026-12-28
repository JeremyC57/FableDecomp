// Behaviour test for 0x007FC8E0: CTCKraken::OnInitialActivate() -- the boss component, the definition, the centre marker, the start values, the phase of the boss, no target and no orbs
// With and without a boss component, with a definition that others own too, with one that nobody else owns, and without one.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* kraken);
#pragma comment(linker, "/alternatename:@Function@4=?OnInitialActivate@CTCKraken@@UAEXXZ")
struct Definition { void** Table; long Count; }; static Definition g_definition; static char g_kraken[0x100], g_thing[0x200], g_boss[8], g_targeted[0x20], g_end[8]; static long g_phase; static bool g_hasDefinition;
class CKrakenDef; template<class T> class CDefPointer; class CDefClassBase { public: template<class T> bool GetSubDef(CDefPointer<const T>* result) const; };      // defined in C++: /alternatename does not bind this name
template<> bool CDefClassBase::GetSubDef<CKrakenDef>(CDefPointer<const CKrakenDef>* result) const { Log("subdef"); CHECK((void*)this == (g_hasDefinition ? &g_definition : 0) && (char*)result == g_kraken + 0xC); return true; }
extern "C" void __fastcall GetCentreMarker(void* kraken) { Log("marker"); CHECK(kraken == g_kraken); }
extern "C" void __fastcall Clear(void* list) { Log("clear"); CHECK(list == g_kraken + 0x30); }
extern "C" long __fastcall GetBossPhase(void* boss) { Log("phase?"); CHECK(boss == g_boss); return g_phase; }
extern "C" void __fastcall SetPhase(void* kraken, void*, long phase) { Log("setphase"); CHECK(kraken == g_kraken && phase == g_phase && At<long>(g_kraken, 0x58) == 0 && At<void*>(g_kraken, 0x48) == g_end); }
static void __fastcall Gone(Definition* definition) { Log("gone"); CHECK(definition == &g_definition && definition->Count == 0); }
static void __fastcall Wrong(void*) { CHECK(false); }
#pragma comment(linker, "/alternatename:?GetCentreMarker@CTCKraken@@AAEXXZ=@GetCentreMarker@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?GetBossPhase@CTCBoss@@QBEJXZ=@GetBossPhase@4")
#pragma comment(linker, "/alternatename:?SetPhase@CTCKraken@@AAEXW4EKrakenBossPhase@1@@Z=@SetPhase@12")
int main()
{
    void* table[3] = { (void*)Wrong, (void*)Gone, (void*)Wrong }; struct Pair { long Type; void* Component; }; int i;
    for (int boss = 0; boss < 2; ++boss) for (int owner = 0; owner < 3; ++owner) for (g_phase = 0; g_phase < 4; ++g_phase) {
        Pair components[] = { { 3, 0 }, { 9, g_targeted }, { 0x50, 0 }, { 0xAD, g_boss }, { 0xB0, 0 } }; g_definition.Table = table; g_definition.Count = owner; g_hasDefinition = owner != 2;
        memset(g_thing, 0xFF, sizeof g_thing); if (!boss) At<long>(g_thing, 0x34) = ~0x2000; At<void*>(g_thing, 0x44) = components; At<void*>(g_thing, 0x48) = components + 5; At<void*>(g_thing, 0x70) = g_hasDefinition ? &g_definition : 0; char thing[sizeof g_thing]; memcpy(thing, g_thing, sizeof thing);
        memset(g_kraken, 0x5A, sizeof g_kraken); At<void*>(g_kraken, 4) = g_thing; At<void*>(g_kraken, 0x44) = g_end; if (!boss) At<void*>(g_kraken, 0x40) = g_boss; char want[sizeof g_kraken]; memcpy(want, g_kraken, sizeof want); memset(g_targeted, 0x77, sizeof g_targeted);
        Function(g_kraken); EXPECT(owner == 0 ? "subdef gone marker clear phase? setphase " : "subdef marker clear phase? setphase "); CHECK(g_definition.Count == owner);
        At<void*>(want, 0x40) = g_boss; At<void*>(want, 0x48) = g_end; At<long>(want, 0x58) = 0; want[0x50] = want[0x5C] = 0; CHECK(!memcmp(want, g_kraken, sizeof want)); thing[0x15C] = (char)0xDF; CHECK(!memcmp(thing, g_thing, sizeof thing));
        for (i = 0; i < (int)sizeof g_targeted; ++i) CHECK(g_targeted[i] == (i == 0x10 ? 0 : 0x77));
    }
    printf(g_fails ? "007fc8e0_TEST FAIL\n" : "007fc8e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
