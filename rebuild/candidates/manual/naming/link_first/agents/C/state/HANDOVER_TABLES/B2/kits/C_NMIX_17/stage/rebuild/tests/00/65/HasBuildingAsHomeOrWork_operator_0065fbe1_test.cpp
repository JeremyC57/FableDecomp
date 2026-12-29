// Behaviour test for 0x0065FBE1: HasBuildingAsHomeOrWork::operator()(creature) -- whether the living creature lives or works in the building
// No creature, a dead one, home and work building each this one, another or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" bool __fastcall Function(const void* self, void* edx, const void* creature);
#pragma comment(linker, "/alternatename:@Function@12=??RHasBuildingAsHomeOrWork@@QBE_NABV?$CIntelligentPointer@VCThingAICreature@@@@@Z")
static char g_pointer[8], g_thing[0x200], g_buildings[2]; static void *g_item, *g_home, *g_work;
extern "C" void* __fastcall GetItem(const char* pointer) { if (pointer == g_pointer) return g_item; if (pointer == g_thing + 0x168) return g_home; CHECK(pointer == g_thing + 0x170); return g_work; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
int main()
{
    void* self = g_buildings; void* choice[3] = { 0, g_buildings, g_buildings + 1 };
    for (int k = 0; k < 27; ++k) { int state = k % 3; g_item = state ? g_thing : 0; g_thing[0x91] = state == 1; g_home = choice[k / 3 % 3]; g_work = choice[k / 9]; CHECK((FillStack(), Function)(&self, 0, g_pointer) == (state == 2 && (g_home == self || g_work == self))); }
    printf(g_fails ? "0065fbe1_TEST FAIL\n" : "0065fbe1_TEST PASS\n");
    return g_fails ? 1 : 0;
}
