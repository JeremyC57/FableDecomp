// Behaviour test for 0x00698B20 CGameCameraManager::PlayCameraSoundThroughObservedThing: includes the source of the row. The sound goes to the function of the file with the observed thing (may be none) and the definition at +0x134.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "00698b20.cpp"
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:?PreparePendingMode@CGameCameraManager@@AAEXV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z=_Never")
#pragma comment(linker, "/alternatename:@Row@12=?PlayCameraSoundThroughObservedThing@CGameCameraManager@@QBEXABVCCharString@@@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_manager[0x200], g_thing[0x100], g_definition[0x40]; static char* g_observed; static int g_played; static const char* g_sound;
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_manager + 0x100); return g_observed; }
namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound) { ++g_played; WANT((const void*)thing == g_observed && (const void*)&def == g_definition); g_sound = *(const char* const*)&sound; } }
extern "C" void __fastcall Row(const void* self, int, const void* name);
int main()
{
    const char* sound = "CLICK"; At<void*>(g_manager, 0x134) = g_definition;
    for (int i = 0; i < 2; ++i) { g_observed = i ? g_thing : 0; g_played = 0; g_sound = 0; Row(g_manager, 0, &sound); WANT(g_played == 1 && g_sound == sound); }
    printf(g_bad ? "00698b20_TEST FAIL\n" : "00698b20_TEST PASS\n");
    return g_bad ? 1 : 0;
}
