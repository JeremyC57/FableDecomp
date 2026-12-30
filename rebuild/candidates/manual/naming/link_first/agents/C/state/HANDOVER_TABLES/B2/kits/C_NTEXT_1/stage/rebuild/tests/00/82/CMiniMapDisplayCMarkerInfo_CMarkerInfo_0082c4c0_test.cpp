// Behaviour test for 0x0082C4C0: CMiniMapDisplay::CMarkerInfo::CMarkerInfo(thing, graphic_index, auto_marker) -- a marker of the mini-map for the thing
// The pointer base is made, then gets the thing; index and flag are kept, nothing behind the flag is written.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* self, void*, void* thing, long graphic_index, unsigned int auto_marker);
#pragma comment(linker, "/alternatename:@Function@20=??0CMarkerInfo@CMiniMapDisplay@@QAE@ABVCThing@@J_N@Z")
static unsigned char g_marker[24], g_thing[8];
extern "C" void* __fastcall Construct(void* self) { CHECK(self == g_marker); At<long>(g_marker, 0) = 1; At<void*>(g_marker, 4) = 0; Log("construct"); return self; }
extern "C" void __fastcall SetItem(void* self, void*, void* item) { CHECK(self == g_marker && At<long>(g_marker, 0) != 1); At<void*>(self, 4) = item; Log("set"); }
extern "C" void* __fastcall GetItem(void*) { Log("get"); return 0; }
extern "C" void __fastcall Destroy(void*) { Log("destroy"); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Construct@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@Destroy@4")
int main()
{
    char* const level = Here();
    static const long index[] = { 42, -1, 0, 0x7FFFFFFF };
    for (int i = 0; i < 4; ++i) for (int on = 0; on < 2; ++on) {
        memset(g_marker, 0x5A, sizeof g_marker); Dirty(); CHECK(Function(g_marker, 0, g_thing, index[i], on) == g_marker); EXPECT("construct set ");
        CHECK(At<void*>(g_marker, 4) == g_thing && At<long>(g_marker, 8) == index[i] && g_marker[12] == on);
        for (int b = 13; b < 24; ++b) CHECK(g_marker[b] == 0x5A);
    }
    CHECK(Here() == level);
    printf(g_fails ? "0082c4c0_TEST FAIL\n" : "0082c4c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
