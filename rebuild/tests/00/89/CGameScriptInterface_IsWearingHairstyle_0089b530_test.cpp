// Behaviour test for 0x0089B530 CGameScriptInterface::IsWearingHairstyle(CScriptThing&, const CCharString&) const, linked with the row's object (the test only
// declares the function): a valid thing with the component of the hero's attachable appearance modifiers (94) is asked for the modifier of that name, of type 0; a
// name without a definition (0 or less), another thing or an invalid one gives false.
#include <stdio.h>
#include <string.h>
static char g_log[128]; static void Log(const char* f, long a, long b) { char t[48]; sprintf(t, f, a, b); if (strlen(g_log) + strlen(t) < sizeof(g_log)) strcat(g_log, t); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
class CCharString; static bool g_wears; static long g_index;
enum EHeroAttachableAppearanceModifierType { kType0 };
class CTCHeroAttachableAppearanceModifiers { public: long Data; bool IsWearingAppearanceModifier(long def, EHeroAttachableAppearanceModifierType type) const; };
static CTCHeroAttachableAppearanceModifiers g_modifiers, g_other;
bool CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier(long def, EHeroAttachableAppearanceModifierType type) const { Log(this == &g_modifiers ? "w%ld,%ld " : "!w%ld,%ld ", def, type); return g_wears; }
class CDefinitionManager { public: long GetDefGlobalIndexFromName(const CCharString& name) const; };
static CDefinitionManager* const g_manager = (CDefinitionManager*)0x4320;
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const { Log("i%lx,%lx ", (long)this, (long)&name); return g_index; }   // 0x009AD410
struct Pair { long Key; void* Tc; };
static struct Thing { unsigned long Word[0x20]; Pair Map[4]; } g_thing;                                                // the component bits at +0x20, the sorted component map at +0x44
static void Map(int first, int count) { Pair** v = (Pair**)&g_thing.Word[0x44 / 4]; v[0] = g_thing.Map + first; v[1] = v[2] = g_thing.Map + first + count; }
static bool __fastcall IsValid(void*); static void* __fastcall GetPThing(void*);
static void __fastcall Trap(void*) { Log("trap ", 0, 0); }
static void* g_vtable[0x130 / 4]; static struct { void** Vtable; } g_script = { g_vtable }; static bool g_valid;
static bool __fastcall IsValid(void* self) { Log(self == &g_script ? "v " : "!v ", 0, 0); return g_valid; }
static void* __fastcall GetPThing(void* self) { Log(self == &g_script ? "t " : "!t ", 0, 0); return &g_thing; }
class CScriptThing;
class CGameScriptInterface { public: long Pad[3]; CDefinitionManager* DefinitionManager; virtual bool IsWearingHairstyle(CScriptThing& thing, const CCharString& name) const; };   // the manager at +0x10
static union { double Align; long Word[8]; } g_interface;
static bool Run()
{
    g_log[0] = 0; g_interface.Word[4] = (long)g_manager;
    return ((const CGameScriptInterface*)&g_interface)->CGameScriptInterface::IsWearingHairstyle(*(CScriptThing*)&g_script, *(const CCharString*)0x1230);
}
int main()
{
    int i; for (i = 0; i < 0x130 / 4; ++i) g_vtable[i] = (void*)Trap; g_vtable[0x12c / 4] = (void*)IsValid; g_vtable[0x2c / 4] = (void*)GetPThing;
    g_thing.Word[0x28 / 4] = 0x40000000; Pair map[4] = { { 4, &g_other }, { 94, &g_modifiers }, { 95, &g_other }, { 200, &g_other } }; memcpy(g_thing.Map, map, sizeof(map));
    for (i = 0; i < 2; ++i) {                             // first and only component, or one of four
        Map(i, i ? 1 : 4); g_valid = true; g_index = 7; g_wears = true; CHECK(Run() && strcmp(g_log, "v t i4320,1230 w7,0 ") == 0);
        g_wears = false; CHECK(!Run() && strcmp(g_log, "v t i4320,1230 w7,0 ") == 0); g_wears = true;
        g_index = 1; CHECK(Run()); g_index = 0; CHECK(!Run() && strcmp(g_log, "v t i4320,1230 ") == 0); g_index = -1; CHECK(!Run() && strcmp(g_log, "v t i4320,1230 ") == 0);
    }
    g_index = 7; g_valid = false; CHECK(!Run() && strcmp(g_log, "v ") == 0);
    g_valid = true; g_thing.Word[0x28 / 4] = 0xBFFFFFFF; CHECK(!Run() && strcmp(g_log, "v t ") == 0);                  // no such component
    printf("0089b530_TEST PASS\n");
    return 0;
}
