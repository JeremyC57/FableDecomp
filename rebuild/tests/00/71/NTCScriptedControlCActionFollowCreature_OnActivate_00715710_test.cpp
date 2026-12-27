// Behaviour test for 0x00715710: NTCScriptedControl::CActionFollowCreature::OnActivate() -- frees the creature to move, gives it the physics of a navigator, sneaks when the target sneaks, and lets
// It links the row's own object. Expected from the code of Fable.exe: a creature that cannot move is freed for it; any physics but that of the navigator is kept as a copy and replaced, with its position and axes; the action sneaks when the creature it follows does; pushing is switched off unless the action avoids dynamic obstacles.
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
#pragma comment(linker, "/alternatename:@Function@4=?OnActivate@CActionFollowCreature@NTCScriptedControl@@UAEXXZ")
static bool g_able;
extern "C" bool __fastcall IsAbleToMove(const void* thing) { Log("able?"); CHECK(thing == g_thing); return g_able; }
#pragma comment(linker, "/alternatename:?IsAbleToMove@NCreatureMode@@YI_NABVCThing@@@Z=@IsAbleToMove@4")
extern "C" void __fastcall RemoveModes(void* thing) { Log("unblock"); CHECK(thing == g_thing); }
#pragma comment(linker, "/alternatename:?RemoveMovementBlockingModes@NCreatureMode@@YIXAAVCThing@@@Z=@RemoveModes@4")
extern "C" bool __fastcall TextDiffers(const Text* text, void*, const char* other) { return strcmp(*text, other) != 0; }
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@TextDiffers@12")
extern "C" void* __fastcall TextCreated(Text* text, void*, const char* source, long length) { CHECK(length == -1); *text = source; return text; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextCreated@16")
extern "C" void* __fastcall Clone(void* component) { Log("clone"); CHECK(component == &g_physics); return &g_old; }
#pragma comment(linker, "/alternatename:?Clone@CTCBase@@QAEPAV1@XZ=@Clone@4")
// The creature to follow: a script thing that answers whether it lives and what it stands for.
static char g_target[0x80], g_stealth[0x10]; static bool g_alive;
static bool __fastcall IsAlive(void* script) { Log("alive?"); CHECK(script == g_action + 0xC); return g_alive; }
static void* __fastcall GetPThing(void* script) { Log("thing"); CHECK(script == g_action + 0xC); return g_target; }
static void* g_scriptTable[79];
int main()
{
    for (int k = 0; k < 64; ++k) {
        bool navigator = (k & 2) != 0, sneaks = (k & 8) != 0, stealth = (k & 16) != 0, avoid = (k & 32) != 0;
        Prepare(); g_able = (k & 1) != 0; g_alive = (k & 4) != 0; g_pushable = (k & 1) != 0; g_physics.Name = navigator ? "CTCPhysicsNavigator" : "CTCPhysicsStandard";
        for (int i = 0; i < 79; ++i) g_scriptTable[i] = (void*)Wrong; g_scriptTable[75] = (void*)IsAlive; g_scriptTable[11] = (void*)GetPThing; At<void*>(g_action, 0xC) = g_scriptTable;
        memset(g_target, 0, sizeof g_target); At<unsigned long>(g_target, 0x24) = stealth ? 0x400000 : 0; g_entries[0].type = 7; g_entries[0].component = 0; g_entries[1].type = 0x36; g_entries[1].component = g_stealth;
        At<void*>(g_target, 0x44) = g_entries; At<void*>(g_target, 0x48) = g_entries + 2; g_stealth[0xF] = sneaks;
        At<bool>(g_action, 0x25) = avoid; At<unsigned char>(g_action, 0x26) = 0xAB; At<void*>(g_action, 0x18) = g_script;
        char want[256]; sprintf(want, "able? %sname text- %salive? %s%s", g_able ? "" : "unblock ", navigator ? "" : "clone axes base+ add CTCPhysicsNavigator text- base- ", g_alive ? "thing " : "", g_alive && stealth && sneaks ? "sneak " : "");
        if (!avoid) strcat(want, "pushable? nopush ");
        Function(g_action); EXPECT(want);
        CHECK(At<bool>(g_action, 8) && At<void*>(g_action, 0x18) == (navigator ? 0 : &g_old) && At<unsigned char>(g_action, 0x26) == (avoid ? 0xAB : g_pushable));
    }
    printf(g_fails ? "00715710_TEST FAIL\n" : "00715710_TEST PASS\n");
    return g_fails ? 1 : 0;
}
