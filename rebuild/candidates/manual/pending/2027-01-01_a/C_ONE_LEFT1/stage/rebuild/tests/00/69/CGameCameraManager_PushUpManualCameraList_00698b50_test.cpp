// Behaviour test for 0x00698B50 CGameCameraManager::PushUpManualCameraList: includes the source of the row. With a living observed thing, no pending module and no unfinished one, the list goes one camera back and prepares its mode; at the start of the list only the error sound comes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "00698b50.cpp"
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Make@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:?PreparePendingMode@CGameCameraManager@@AAEXV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z=@Prepare@12")
#pragma comment(linker, "/alternatename:@Row@4=?PushUpManualCameraList@CGameCameraManager@@QAEXXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_manager[0x200], g_thing[0x100], g_definition[0x40]; static char* g_observed; static int g_played; static const char* g_sound;
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_manager + 0x100); return g_observed; }
namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound) { ++g_played; WANT((const void*)thing == g_observed && (const void*)&def == g_definition); g_sound = *(const char* const*)&sound; } }
static int g_strings, g_prepared; struct Mode { void* table; long references; }; static Mode g_modes[4];
extern "C" void* __fastcall Make(const char** self, int, const char* text, long length) { WANT(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_strings; }
extern "C" void __fastcall Prepare(void* self, int, Mode* mode) { WANT(self == g_manager && !g_played); g_prepared = (int)(mode - g_modes) + 1; WANT(mode->references == 2); --mode->references; }
static bool g_finished; static bool __fastcall Finished(void*) { return g_finished; }
extern "C" void __fastcall Row(void* self);
int main()
{
    static void* table[4] = { (void*)Never, (void*)Never, (void*)Finished, (void*)Never }; static void* module = table; static Mode* list[4]; int i, at, thing, pending, current;
    for (thing = 0; thing < 3; ++thing) for (pending = 0; pending < 2; ++pending) for (current = 0; current < 3; ++current) for (at = 0; at < 4; ++at) {
        memset(g_manager, 0x5A, sizeof g_manager); for (i = 0; i < 4; ++i) { g_modes[i].references = 1; list[i] = g_modes + i; }
        g_observed = thing ? g_thing : 0; g_thing[0x91] = (char)(thing == 2 ? 0xFF : 0xFE); At<void*>(g_manager, 0xDC) = pending ? &module : 0; At<void*>(g_manager, 0xD4) = current ? &module : 0; g_finished = current == 2;
        At<Mode**>(g_manager, 0x108) = list; At<Mode**>(g_manager, 0x10C) = list + 4; At<Mode**>(g_manager, 0x114) = list + at; At<void*>(g_manager, 0x134) = g_definition;
        g_played = g_prepared = g_strings = 0; g_sound = ""; Row(g_manager); bool runs = thing == 1 && !pending && current != 1;
        WANT(g_manager[0x12D] == 0 && g_manager[0x12C] == 1 && g_strings == 0 && g_played == runs); WANT(!runs || strcmp(g_sound, at ? "CAMERA_LIST_PUSH_UP" : "CAMERA_LIST_PUSH_ERROR") == 0);
        WANT(g_prepared == (runs ? at : 0) && At<Mode**>(g_manager, 0x114) == list + (runs && at ? at - 1 : at)); for (i = 0; i < 4; ++i) WANT(g_modes[i].references == 1);
    }
    printf(g_bad ? "00698b50_TEST FAIL\n" : "00698b50_TEST PASS\n");
    return g_bad ? 1 : 0;
}
