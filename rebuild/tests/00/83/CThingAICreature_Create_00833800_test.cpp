// Behaviour test for 0x00833800: CThingAICreature::Create(def_index, position, creation_type, init) -- allocates and builds an AI creature, gives it its physics and activates it; null when a step
// It links the row's own object. Expected from the code of Fable.exe: the creature is allocated and built, gets its physics from the position and the default axes, then it is activated; when a step fails the result is null.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(long index, const float* position, long type, const void* extra);
#pragma comment(linker, "/alternatename:@Function@16=?Create@CThingAICreature@@SIPAV1@JABVC3DVector@@JABVCThingAICreatureInit@@@Z")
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
static char g_thing[0x1D8]; static bool g_alloc, g_construct, g_activate; static const int g_extra = 0;
extern "C" bool __fastcall DoActivationSequence(void* thing) { Log("activate"); CHECK(thing == g_thing); return g_activate; }
#pragma comment(linker, "/alternatename:?DoActivationSequence@CThing@@QAE_NXZ=@DoActivationSequence@4")
extern "C" void* __fastcall New(unsigned int size, bool flag) { Log("new"); CHECK(size == 0x1D8 && !flag); return g_alloc ? g_thing : 0; }
#pragma comment(linker, "/alternatename:??2CThing@@KIPAXI_N@Z=@New@8")
extern "C" void* __fastcall Created(void* thing) { Log("creature+"); CHECK(thing == g_thing); return thing; }
#pragma comment(linker, "/alternatename:??0CThingAICreature@@QAE@XZ=@Created@4")
extern "C" bool __fastcall Build(void* thing, void*, long index, const float* position, long type, const void* init)
{
    Log("build"); CHECK(thing == g_thing && index == 77 && position == g_position && type == 5 && init == &g_extra);
    CHECK(memcmp(g_thing + 0xE8, g_position, 12) == 0); return g_construct;                         // InitialPos is set before
}
#pragma comment(linker, "/alternatename:?ConstructFromParams@CThingAICreature@@IAE_NJABVC3DVector@@JABVCThingAICreatureInit@@@Z=@Build@24")
int main()
{
    g_physics[0] = g_physicsTable;
    for (int k = 0; k < 8; ++k) {
        g_alloc = (k & 1) != 0; g_construct = (k & 2) != 0; g_activate = (k & 4) != 0; memset(g_thing, 0xAB, sizeof g_thing); At<void*>(g_thing, 0x60) = g_physics;
        void* made = Function(77, g_position, 5, &g_extra);
        CHECK(made == (k == 7 ? g_thing : 0));                       // a thing only when all three steps succeed
        if (!g_alloc) EXPECT("new "); else if (!g_construct) EXPECT("new creature+ build "); else { EXPECT("new creature+ build base+ physics base- activate "); CheckParams(); }
        CHECK(memcmp(g_thing + 0xE8, g_alloc ? (void*)g_position : (void*)g_thing, 12) == 0 && At<unsigned char>(g_thing, 0xE7) == 0xAB && At<unsigned char>(g_thing, 0xF4) == 0xAB);
    }
    printf(g_fails ? "00833800_TEST FAIL\n" : "00833800_TEST PASS\n");
    return g_fails ? 1 : 0;
}
