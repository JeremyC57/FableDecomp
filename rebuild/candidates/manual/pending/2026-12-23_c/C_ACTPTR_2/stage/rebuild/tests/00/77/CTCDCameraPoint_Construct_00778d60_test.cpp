// Behaviour test for 0x00778D60: CTCDNavigationSeed::Construct(const C3DVector& position) -- the physics component of the thing gets physics parameters of the position and the default axes (up is
// It links the row's own object. Expected from the code of Fable.exe: the position and the default axes go to ConstructFromParams of the physics component, slot 3.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* component, void* edx, const float* position);
#pragma comment(linker, "/alternatename:@Function@12=?Construct@CTCDNavigationSeed@@AAEXABVC3DVector@@@Z")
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
int main()
{
    static char thing[0x80], component[0x10]; g_physics[0] = g_physicsTable; At<void*>(component, 4) = thing; At<void*>(thing, 0x60) = g_physics;
    Function(component, 0, g_position); EXPECT("base+ physics base- "); CheckParams();
    printf(g_fails ? "00778d60_TEST FAIL\n" : "00778d60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
