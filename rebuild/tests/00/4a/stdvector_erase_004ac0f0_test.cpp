// Behaviour test for 0x004AC0F0: std::vector<CIntelligentPointer<CThing> >::erase(first, last) -- the tail moves down, what is behind it is destroyed
// Six pointers of 8 bytes, every range; the place of the first one is returned. The __copy of the same object runs with it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* self, void*, void* first, void* last);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCThing@@@@PAV3@0@Z")
struct Pointer { void** table; long item; }; static Pointer g_element[7]; static Pointer* g_vector[4]; static void* g_table[1]; static int g_destroyed, g_at, g_set;
static void* __fastcall Delete(Pointer* self, void*, unsigned int flags) { CHECK(flags == 0 && self == g_element + g_at + g_destroyed); ++g_destroyed; return self; }
extern "C" long __fastcall GetItem(const Pointer* self) { return self->item; }
extern "C" void __fastcall SetItem(Pointer* self, void*, long item) { CHECK(!g_destroyed); self->item = item; ++g_set; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
int main()
{
    char* const level = Here();
    g_table[0] = (void*)Delete; for (int from = 0; from <= 6; ++from) for (int to = from; to <= 6; ++to) {
        int i; for (i = 0; i < 7; ++i) { g_element[i].table = g_table; g_element[i].item = 100 + i; } g_vector[0] = g_element; g_vector[1] = g_element + 6; g_vector[2] = g_element + 7; g_vector[3] = (Pointer*)0x5A5A5A5A; g_destroyed = g_set = 0; g_at = 6 - (to - from);
        CHECK((Dirty(), Function(g_vector, 0, g_element + from, g_element + to)) == g_element + from); CHECK(g_vector[0] == g_element && g_vector[1] == g_element + g_at && g_vector[2] == g_element + 7 && g_vector[3] == (Pointer*)0x5A5A5A5A);
        CHECK(g_destroyed == to - from && g_set == 6 - to); for (i = 0; i < 7; ++i) CHECK(g_element[i].table == g_table && g_element[i].item == 100 + (i < from || i >= g_at ? i : i + to - from));
    }
    CHECK(Here() == level);
    printf(g_fails ? "004ac0f0_TEST FAIL\n" : "004ac0f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
