// Behaviour test for 0x005BB80F: the component lookup of interface type 0x5C: the presence bit, then the entry of the sorted component map
// linked with the row's own object; the bit test is the test's own function. A set bit without an entry gives what stands at the map's end, as in Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SEntry { long Type; void* Component; };                                 // one entry of the component map
struct SThing { char Head[0x20]; unsigned long Present[9]; SEntry* First; SEntry* Last; SEntry* Capacity; long Compare; char Tail[0x10]; };   // bits +0x20, map +0x44
static SThing g_thing; static int g_tests; static unsigned long g_answer;
extern "C" unsigned long __fastcall TestBit(void* bits, int, unsigned int type) { ++g_tests; CHECK(bits == g_thing.Present && type == 0x5C); return g_answer; }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@TestBit@12")
extern "C" unsigned long __fastcall Function(SThing* self, int, void** out);
#pragma comment(linker, "/alternatename:@Function@12=??$PeekTC@$$CBVCTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@@CThing@@QBE_NPAPBVCTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@@Z")
static char g_c[6];                                                            // the components are only compared by address
static void Look(SEntry* first, int count, void* expected)
{
    void* out[2] = { 0, (void*)0x1234 };
    g_thing.First = first; g_thing.Last = g_thing.Capacity = first + count; g_tests = 0; g_answer = 0xFFFFFF01;     // only the low byte is a bool
    CHECK((unsigned char)Function(&g_thing, 0, out) == 1 && g_tests == 1);
    CHECK(out[0] == expected && out[1] == (void*)0x1234);
    CHECK(g_thing.First == first && g_thing.Last == first + count);
}
int main()
{
    // sorted entries; the one behind the end is only read where the type is missing
    SEntry with[6] = { { 0, g_c }, { 0x5C - 1, g_c + 1 }, { 0x5C, g_c + 2 }, { 0x5C + 1, g_c + 3 }, { 0x5C + 9, g_c + 4 }, { 0x5C, g_c + 5 } };
    Look(with, 5, g_c + 2); Look(with + 1, 2, g_c + 2); Look(with + 2, 1, g_c + 2); Look(with + 2, 3, g_c + 2);      // in the middle, last, alone, first
    Look(with, 2, g_c + 2); Look(with, 0, g_c); Look(with + 3, 2, g_c + 5);                                         // all smaller; an empty map; all greater
    SEntry without[5] = { { 0, g_c }, { 0x5C - 1, g_c + 1 }, { 0x5C + 1, g_c + 3 }, { 0x5C + 9, g_c + 4 }, { 0x7FFFFFFF, g_c + 5 } };
    Look(without, 4, g_c + 5);                                                 // missing in the middle: not the next greater entry
    // no presence bit: false, the map is not asked and nothing is written
    void* out = (void*)0x5678; g_thing.First = with; g_thing.Last = with + 5; g_tests = 0; g_answer = 0xFFFFFF00;
    CHECK((unsigned char)Function(&g_thing, 0, &out) == 0 && g_tests == 1 && out == (void*)0x5678);
    printf(g_fails ? "005bb80f_TEST FAIL\n" : "005bb80f_TEST PASS\n");
    return g_fails ? 1 : 0;
}
