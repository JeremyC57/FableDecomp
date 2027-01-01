// Behaviour test of 0x00C1AE20, run on the object of the unit: an empty tree on the allocator it gets: root and last hit are the sentinel, whose links go to itself and which is black and without a parent.
#define ROW "00c1ae20"
#define PASS "00c1ae20_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
extern "C" void* __fastcall MakeMapR(void* self, int, void* allocator);
#pragma comment(linker, "/alternatename:@MakeMapR@12=??0?$PKCTRRedblackMap@KPAUSOpenFile@@@@QAE@PAV?$IMapNodeAllocator@U?$PKCTRRedblackMapNode@KPAUSOpenFile@@@@@@@Z")
static void Test()
{
    memset(g_raw, 0x33, sizeof g_raw); CHECK(Dirty(MakeMapR)(&g_map, 0, (void*)0x1234) == &g_map); CHECK(g_map.PAllocator == (void*)0x1234 && g_map.Root == g_nil && g_map.LastFound == g_nil && g_nil->Left == g_nil && g_nil->Right == g_nil && g_nil->Parent == 0 && g_nil->Colour == 0);
    CHECK(g_nil->Key == 0x33333333 && g_nil->Value == (SOpenFile*)0x33333333); CHECK(((long*)&g_map)[-1] == 0x33333333 && ((long*)(&g_map + 1))[0] == 0x33333333);
}
