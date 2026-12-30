// Behaviour test for 0x007B8570: CTCTavernTable::GetSeatState(seat) -- the flag of the seat; false for a seat the table does not have
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }

extern "C" bool __fastcall Function(void* self, void*, long seat);
#pragma comment(linker, "/alternatename:@Function@12=?GetSeatState@CTCTavernTable@@QAE_NJ@Z")

// Named by other functions of the object, never called here.
extern "C" void Unexpected() { printf("unexpected call\n"); exit(1); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFCharStringToInt@@YIJABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetSubString@CCharString@@QBE?AV1@KK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetName@CTCNamedUserActionPoints@@QAEXJAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFreeNamedActionPoint@CTCNamedUserActionPoints@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@VCCharString@@AAJJ_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFullNamedActionPoint@CTCNamedUserActionPoints@@QAE_NAAVCThing@@VCCharString@@AAJJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
int main()
{
    static char table[0x60], flags[16];
    for (int n = 0; n <= 8; ++n) for (int set = 0; set < 256; ++set) {
        memset(table, 0x5A, sizeof table); memset(flags, 1, sizeof flags); for (int i = 0; i < 8; ++i) flags[i] = set >> i & 1; At<char*>(table, 0x34) = flags; At<char*>(table, 0x38) = flags + n; At<char*>(table, 0x3C) = flags + 16;
        for (long seat = -1; seat < 12; ++seat) CHECK(Function(table, 0, seat) == (seat >= 0 && seat < n && (set >> seat & 1)));
    }
    printf(g_fails ? "007b8570_TEST FAIL\n" : "BEHAVIOR_OK 007b8570\n");
    return g_fails ? 1 : 0;
}
