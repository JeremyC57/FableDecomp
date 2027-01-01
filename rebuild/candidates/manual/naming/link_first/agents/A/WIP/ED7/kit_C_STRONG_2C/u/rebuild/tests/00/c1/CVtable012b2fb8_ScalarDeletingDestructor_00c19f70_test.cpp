// Behaviour test of 0x00C19F70, run on the object of the unit: slot 1 of the table of the interface: destroys, frees only when bit 0 is set, returns the object.
#define ROW "00c19f70"
#define PASS "00c19f70_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* g_baseTable[2];      // class table 0x012B2FB8
#pragma comment(linker, "/alternatename:_g_baseTable=??_7PKCFileManager@@6B@")
static void Test()
{
    typedef void* (__fastcall* End)(void* self, int, unsigned int flags); End end = (End)g_baseTable[1]; g_watch = true;
    for (unsigned int f = 0; f < 4; ++f) { long a[2] = { 1, 2 }; g_deleted = 0; CHECK(Dirty(end)(a, 0, f) == a); CHECK(a[0] == (long)g_baseTable && a[1] == 2 && g_deleted == (f & 1 ? a : 0)); ORDER(f & 1 ? "d" : ""); }
}
