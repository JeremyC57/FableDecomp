// Behaviour test for 0x004AB8F0: IS_THING_ALIVE<CIntelligentPointer<CThingAICreature> >(thing) -- whether the pointer holds a thing that is not dead
// An empty pointer, a living and a dead thing, with the other bits of the byte clear and set.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" bool __fastcall Function(const void* pointer);
#pragma comment(linker, "/alternatename:@Function@4=??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingAICreature@@@@@@YI_NABV?$CIntelligentPointer@VCThingAICreature@@@@@Z")
static char g_pointer[8], g_thing[0x100]; static void* g_item; static int g_reads;
extern "C" void* __fastcall GetItem(const void* pointer) { CHECK(pointer == g_pointer); ++g_reads; return g_item; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
int main()
{
    g_item = 0; CHECK(!(FillStack(), Function)(g_pointer) && g_reads == 1); g_item = g_thing;
    for (int k = 0; k < 256; ++k) { memset(g_thing, 0xFF * (k & 1 ^ 1), sizeof g_thing); g_thing[0x91] = (char)k; g_reads = 0; CHECK((FillStack(), Function)(g_pointer) == !(k & 1)); CHECK(g_reads == 2); }
    printf(g_fails ? "004ab8f0_TEST FAIL\n" : "004ab8f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
