// Behaviour test for 0x007158F0: NTCScriptedControl::CActionFollowCreature::OnCleanup() -- the old physics comes back at the present position, sneaking ends, pushing and avoiding are as before
// It links the row's own object. Expected from the code of Fable.exe: the old physics component comes back with the position and the axes of the present one and its copy is deleted; sneaking ends; pushing is as it was; the navigation avoids everything again.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
typedef const char* Text;                                                // the only member of a CCharString
extern "C" void __fastcall Function(void* action);
// The parameters live on the stack of the function: a base class that notes who comes and goes.
static void* g_params;
extern "C" void* __fastcall BaseCreated(void* object) { Log("base+"); g_params = object; return object; }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseCreated@4")
extern "C" void __fastcall BaseDestroyed(void* object) { Log("base-"); CHECK(object == g_params); g_params = 0; }
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseDestroyed@4")
extern "C" void* ParamsTable[];                                         // the class table of CTCParamsPhysicsBase in the row's object
#pragma comment(linker, "/alternatename:_ParamsTable=??_7CTCParamsPhysicsBase@@6B@")
static char g_action[0x28], g_script[0x10], g_thing[0x80]; static const float g_axes[6] = { 0.25f, 0.5f, 0.75f, -1.0f, -2.0f, -3.0f };
struct Entry { long type; void* component; }; static Entry g_entries[2];                                // the components of the thing, sorted by type
struct Physics { void** Table; char Rest[8]; float Position[3]; Text Name; };                            // a physics component; the name is the test's own member
static Physics g_physics, g_old; static bool g_pushable;
static void __fastcall Wrong(void*) { CHECK(false); }
static void* __fastcall Delete(void* physics, void*, unsigned int flags) { Log("delete"); CHECK(physics == &g_old && flags == 1); return physics; }
static Text* __fastcall GetClassTypeName(Physics* physics, void*, Text* result) { Log("name"); *result = physics->Name; return result; }
static const float* __fastcall GetRHSet(Physics* physics) { Log("axes"); CHECK(physics == &g_physics); return g_axes; }
static bool __fastcall IsPushable(Physics* physics) { Log("pushable?"); CHECK(physics == &g_physics); return g_pushable; }
static void __fastcall SetPushable(Physics* physics, void*, bool pushable) { Log(pushable ? "push" : "nopush"); CHECK(physics == &g_physics); }
static void* g_table[90];
extern "C" void __fastcall TextDestroyed(Text* text) { Log("text-"); *text = 0; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextDestroyed@4")
extern "C" void* __fastcall AddTC(void* thing, void*, const Text* name, bool activate, const char* params)
{
    Log("add"); Log(*name); CHECK(thing == g_thing && activate && params == (char*)g_params && *(void**)params == (void*)ParamsTable);
    CHECK(memcmp(params + 4, g_physics.Position, 12) == 0 && memcmp(params + 0x10, g_axes, 24) == 0); return 0;             // position and axes of the physics before
}
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddTC@20")
extern "C" void __fastcall SetAsSneaking(void* action, void*, bool sneaking) { Log(sneaking ? "sneak" : "nosneak"); CHECK(action == g_action); }
#pragma comment(linker, "/alternatename:?SetAsSneaking@CActionFollowCreature@NTCScriptedControl@@AAEX_N@Z=@SetAsSneaking@12")
static void Prepare()
{
    for (int i = 0; i < 90; ++i) g_table[i] = (void*)Wrong;
    g_table[0] = (void*)Delete; g_table[22] = (void*)GetClassTypeName; g_table[72] = (void*)GetRHSet; g_table[83] = (void*)IsPushable; g_table[84] = (void*)SetPushable;
    memset(g_action, 0, sizeof g_action); memset(g_thing, 0, sizeof g_thing); At<void*>(g_action, 4) = g_script; At<void*>(g_script, 4) = g_thing; At<void*>(g_thing, 0x60) = &g_physics;
    g_physics.Table = g_old.Table = g_table; g_physics.Position[0] = 1.5f; g_physics.Position[1] = -2.25f; g_physics.Position[2] = 300.0f;
}
#pragma comment(linker, "/alternatename:@Function@4=?OnCleanup@CActionFollowCreature@NTCScriptedControl@@UAEXXZ")
static char g_navigation[0x10];
extern "C" void __fastcall SetPThingToNotAvoid(void* navigation, void*, const void* thing) { Log("avoid"); CHECK(navigation == g_navigation && thing == 0); }
#pragma comment(linker, "/alternatename:?SetPThingToNotAvoid@CTCCreatureNavigation@@QAEXPBVCThing@@@Z=@SetPThingToNotAvoid@12")
int main()
{
    for (int k = 0; k < 32; ++k) {
        bool old = (k & 1) != 0, sneaking = (k & 2) != 0, avoid = (k & 4) != 0, before = (k & 8) != 0, navigation = (k & 16) != 0;
        Prepare(); g_old.Name = "CTCPhysicsStandard"; At<void*>(g_action, 0x18) = old ? &g_old : 0; At<bool>(g_action, 0x1C) = sneaking; At<bool>(g_action, 0x25) = avoid; At<bool>(g_action, 0x26) = before;
        At<unsigned char>(g_thing, 0x20) = navigation ? 0x80 : 0; g_entries[0].type = 7; g_entries[0].component = g_navigation; g_entries[1].type = 0x36; g_entries[1].component = 0; At<void*>(g_thing, 0x44) = g_entries; At<void*>(g_thing, 0x48) = g_entries + 2;
        char want[256]; sprintf(want, "%s%s%s%s", old ? "axes base+ name add CTCPhysicsStandard text- delete base- " : "", sneaking ? "nosneak " : "", avoid ? "" : before ? "push " : "nopush ", navigation ? "avoid " : "");
        Function(g_action); EXPECT(want); CHECK(At<void*>(g_action, 0x18) == 0);
    }
    printf(g_fails ? "007158f0_TEST FAIL\n" : "007158f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
