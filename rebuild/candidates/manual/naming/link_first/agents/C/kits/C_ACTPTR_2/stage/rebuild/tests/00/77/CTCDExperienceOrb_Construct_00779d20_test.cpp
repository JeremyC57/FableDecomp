// Behaviour test for 0x00779D20: CTCDExperienceOrb::Construct(const C3DVector& position) -- physics at the position with the default axes, then the graphic of the appearance definition for the
// It links the row's own object. Expected from the code of Fable.exe: as for the other components; then the graphic of the appearance definition goes to the graphic component, which has to send it again.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#pragma pack(push, 1)
struct Definition { void** Table; long References; char Rest[0x40]; };
#pragma pack(pop)
extern "C" void __fastcall Function(void* component, void* edx, const float* position);
#pragma comment(linker, "/alternatename:@Function@12=?Construct@CTCDExperienceOrb@@AAEXABVC3DVector@@@Z")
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
// The definition of the thing (slot 14 gives the index of its appearance definition), and that definition.
static Definition g_base, g_appearance; static char g_manager[4]; static long g_index = 4711; static bool g_known; static char g_text[1];
extern "C" void* __fastcall TextCreated(void* text, void*, const char* source, long length) { Log(source); CHECK(length == -1); *(void**)text = g_text; return text; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextCreated@16")
extern "C" void __fastcall TextDestroyed(void* text) { Log("text-"); CHECK(*(void**)text == g_text); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextDestroyed@4")
static long* __fastcall GetSubDefIndex(void* def, void*, void* name) { Log("index"); CHECK(def == &g_base && *(void**)name == g_text); return g_known ? &g_index : 0; }
extern "C" void* __fastcall GetFromGlobalIndex(void* manager, void*, void** result, long index) { Log("def"); CHECK(manager == g_manager && index == g_index); *result = &g_appearance; ++g_appearance.References; return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetFromGlobalIndex@16")
static void* g_defTable[15];
int main()
{
    for (int i = 0; i < 15; ++i) g_defTable[i] = (void*)Wrong; g_defTable[14] = (void*)GetSubDefIndex;
    for (int graphic = 0; graphic < 2; ++graphic) {
        static char thing[0x80], component[0x10], appearance[0x60]; memset(appearance, 0, sizeof appearance); appearance[0x59] = 0x41;
        g_physics[0] = g_physicsTable; At<void*>(component, 4) = thing; At<void*>(thing, 0x60) = g_physics; At<void*>(thing, 0x64) = graphic ? appearance : 0; At<void*>(thing, 0x70) = &g_base;
        g_base.Table = g_appearance.Table = g_defTable; g_base.References = 1; g_appearance.References = 1; At<void*>(&g_base, 0x1C) = g_manager; g_known = true;
        for (int i = 0; i < 14; ++i) At<char>(&g_appearance, 0x25 + i) = (char)(i + 1);
        Function(component, 0, g_position); EXPECT("base+ physics base- CAppearanceDef index text- def "); CheckParams();
        CHECK(g_base.References == 1 && g_appearance.References == 1);                         // every reference is given back
        for (int k = 0; k < 14; ++k) CHECK(appearance[0x44 + k] == (graphic ? k + 1 : 0));
        CHECK(appearance[0x43] == 0 && appearance[0x52] == 0 && appearance[0x59] == (graphic ? 0x43 : 0x41));
    }
    printf(g_fails ? "00779d20_TEST FAIL\n" : "00779d20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
