// Behaviour test for 0x0082D920: CThingBuilding::Create(def_index, position, creation_type, script_name) -- allocates and builds a building, gives it its physics and activates it; null when a step
// It links the row's own object. Expected from the code of Fable.exe: the building is allocated and built, gets its physics from the position and the default axes, then it is activated; when a step fails the result is null.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(long index, const float* position, long type, const void* extra);
#pragma comment(linker, "/alternatename:@Function@16=?Create@CThingBuilding@@SIPAV1@JABVC3DVector@@JABVCCharString@@@Z")
// The parameters live on the stack of the function: a base class that notes who comes and goes.
static void* g_params;
extern "C" void* __fastcall BaseCreated(void* object) { Log("base+"); g_params = object; return object; }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseCreated@4")
extern "C" void __fastcall BaseDestroyed(void* object) { Log("base-"); CHECK(object == g_params); g_params = 0; }
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseDestroyed@4")
extern "C" void* ParamsTable[];                                         // the class table of CTCParamsPhysicsBase in the row's object
#pragma comment(linker, "/alternatename:_ParamsTable=??_7CTCParamsPhysicsBase@@6B@")
// The physics component of the thing: slot 3 of its class table is ConstructFromParams.
static void* g_physics[4]; static float g_seen[9];
static void __fastcall Wrong(void*) { CHECK(false); }
static void __fastcall ConstructFromParams(void* physics, void*, void* params)
{
    Log("physics"); CHECK(physics == g_physics && params == g_params && *(void**)params == (void*)ParamsTable); memcpy(g_seen, (char*)params + 4, sizeof g_seen);
}
static void* g_physicsTable[] = { (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)ConstructFromParams, (void*)Wrong };
static float g_position[3] = { 1.5f, -2.25f, 300.0f };
static void CheckParams()                                              // the position, then the default axes: up is Z, forward is Y
{
    static const float want[9] = { 1.5f, -2.25f, 300.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f };
    for (int i = 0; i < 9; ++i) CHECK(g_seen[i] == want[i]); memset(g_seen, 0xAB, sizeof g_seen);
}
static char g_thing[0x100]; static bool g_alloc, g_construct, g_activate; static const int g_extra = 0;
extern "C" bool __fastcall DoActivationSequence(void* thing) { Log("activate"); CHECK(thing == g_thing); return g_activate; }
#pragma comment(linker, "/alternatename:?DoActivationSequence@CThing@@QAE_NXZ=@DoActivationSequence@4")
extern "C" void* __cdecl Alloc() { Log("alloc"); return g_alloc ? g_thing : 0; }
#pragma comment(linker, "/alternatename:?Alloc@CThingBuilding@@SIPAVCClass@@XZ=_Alloc")
extern "C" bool __fastcall Build(void* thing, void*, long index, const float* position, long type, unsigned long player, const void* name, void* a, void* b, bool c)
{
    Log("build"); CHECK(thing == g_thing && index == 77 && position == g_position && type == 5 && player == 1 && name == &g_extra && !a && !b && c); return g_construct;
}
#pragma comment(linker, "/alternatename:?ConstructFromParams@CThingGameObject@@IAE_NJABVC3DVector@@JKABVCCharString@@PAVCThingPhysical@@2_N@Z=@Build@40")
int main()
{
    g_physics[0] = g_physicsTable;
    for (int k = 0; k < 8; ++k) {
        g_alloc = (k & 1) != 0; g_construct = (k & 2) != 0; g_activate = (k & 4) != 0; memset(g_thing, 0xAB, sizeof g_thing); At<void*>(g_thing, 0x60) = g_physics;
        void* made = Function(77, g_position, 5, &g_extra);
        CHECK(made == (k == 7 ? g_thing : 0));                       // a thing only when all three steps succeed
        if (!g_alloc) EXPECT("alloc "); else if (!g_construct) EXPECT("alloc build "); else { EXPECT("alloc build base+ physics base- activate "); CheckParams(); }
    }
    printf(g_fails ? "0082d920_TEST FAIL\n" : "0082d920_TEST PASS\n");
    return g_fails ? 1 : 0;
}
