// Behaviour test for 0x0082CFD0: CThingBuilding::ConstructFromParams(def_index, position, creation_type, script_name)
// It links the row's own object. Expected from the code of Fable.exe: one call of CThingGameObject::ConstructFromParams for the same thing with the four arguments,
// player 1 between the third and the fourth, no creators and true at the end; its answer is the result. The callee is a stand-in.
#include <stdio.h>
static int g_fails, g_calls; static bool g_answer; static char g_thing[4], g_position[4], g_name[4];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" bool __fastcall Function(void* thing, void* edx, long def_index, const void* position, long creation_type, const void* script_name);
#pragma comment(linker, "/alternatename:@Function@24=?ConstructFromParams@CThingBuilding@@QAE_NJABVC3DVector@@JABVCCharString@@@Z")
extern "C" bool __fastcall Base(void* thing, void*, long def_index, const void* position, long creation_type, unsigned long player, const void* script_name, void* creator, void* original_creator, bool last)
{
    ++g_calls; CHECK(thing == g_thing && def_index == 77 && position == g_position && creation_type == -5 && player == 1 && script_name == g_name && !creator && !original_creator && last); return g_answer;
}
#pragma comment(linker, "/alternatename:?ConstructFromParams@CThingGameObject@@IAE_NJABVC3DVector@@JKABVCCharString@@PAVCThingPhysical@@2_N@Z=@Base@40")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?Alloc@CThingBuilding@@SIPAVCClass@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?DoActivationSequence@CThing@@QAE_NXZ=_Unused")
int main()
{
    for (int i = 0; i < 2; ++i) { g_answer = i != 0; g_calls = 0; CHECK(Function(g_thing, 0, 77, g_position, -5, g_name) == g_answer && g_calls == 1); }
    printf(g_fails ? "0082cfd0_TEST FAIL\n" : "0082cfd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
