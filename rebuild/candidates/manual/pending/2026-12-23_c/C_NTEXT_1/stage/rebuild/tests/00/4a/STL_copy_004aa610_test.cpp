// Behaviour test for 0x004AA610: std::__copy(CIntelligentPointer<CThing>* first, last, result, random access) -- each result takes the item of its source, the end of the result is returned
// 0 to 5 pointers of 8 bytes; the class tables stay; a range that ends before it starts moves nothing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* first, void* last, void* result, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy@PAV?$CIntelligentPointer@VCThing@@@@PAV1@H@std@@YIPAV?$CIntelligentPointer@VCThing@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")
struct Pointer { long table; long item; }; static Pointer g_from[7], g_to[7]; static int g_next;
extern "C" long __fastcall GetItem(const Pointer* self) { CHECK(self == g_from + g_next); return self->item; }
extern "C" void __fastcall SetItem(Pointer* self, void*, long item) { CHECK(self == g_to + g_next); self->item = item; ++g_next; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
int main()
{
    char* const level = Here();
    for (int count = -1; count <= 5; ++count) { int i, n = count < 0 ? 0 : count; for (i = 0; i < 7; ++i) { g_from[i].table = 1; g_from[i].item = 100 + i; g_to[i].table = 2; g_to[i].item = i; } g_next = 0;
        CHECK((Dirty(), Function(g_from, g_from + count, g_to, 0, 0)) == g_to + n && g_next == n); for (i = 0; i < 7; ++i) CHECK(g_from[i].item == 100 + i && g_to[i].table == 2 && g_to[i].item == (i < n ? 100 + i : i)); }
    CHECK(Here() == level);
    printf(g_fails ? "004aa610_TEST FAIL\n" : "004aa610_TEST PASS\n");
    return g_fails ? 1 : 0;
}
