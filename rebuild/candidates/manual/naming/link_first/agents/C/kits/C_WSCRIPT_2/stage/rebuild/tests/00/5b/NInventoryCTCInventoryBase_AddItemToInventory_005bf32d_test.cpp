// Behaviour test for 0x005BF32D: NInventory::CTCInventoryBase::AddItemToInventory(long, long, bool, bool, long, bool)
// linked with the row's own object: hero titles go to the owner's CTCHero, everything else into its category.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct SEntry { long Type; void* Component; };
struct SThing { char Head[0x20]; unsigned long Present[9]; SEntry* First; SEntry* Last; SEntry* Capacity; long Compare; };                      // bits +0x20, map +0x44
struct SInventory { void** VTable; SThing* Parent; char Pad[0x18]; char* First; char* Last; };                                                   // Categories at +0x20
static SThing g_thing; static SInventory g_self; static bool g_title, g_taken; static char g_categories[4], g_hero[4]; static void* g_table[90];
static void Note(const char* f, long a, long b, long c, long d) { char line[128]; sprintf(line, f, a, b, c, d); Log(line); }
extern "C" unsigned long __fastcall IsTitle(long item) { CHECK(item == 1234); return g_title ? 0xFFFFFF01 : 0xFFFFFF00; }
extern "C" long __fastcall CategoryOf(long item) { CHECK(item == 1234); return 9; }
extern "C" void __fastcall SetTitle(char* self, int, long item) { Note("title%ld:%ld", self - g_hero, item, 0, 0); }
namespace NInventory { class CCategory; class CIsInventoryCategory { public: long Category; }; }
namespace std {
template <class _InputIter, class _Predicate> _InputIter __fastcall find_if(_InputIter first, _InputIter last, _Predicate pred);
template <> NInventory::CCategory* __fastcall find_if(NInventory::CCategory* first, NInventory::CCategory* last, NInventory::CIsInventoryCategory pred)
{
    CHECK((char*)first == g_categories && (char*)last == g_categories + 3 && pred.Category == 9); return (NInventory::CCategory*)(g_categories + 1);
}
}
extern "C" unsigned long __fastcall AddItem(char* self, int, long item, unsigned long selected, long price, long count) { CHECK(self == g_categories + 1 && item == 1234); Note("add:%ld,%ld,%ld", (unsigned char)selected, price, count, 0); return g_taken ? 0xFFFFFF01 : 0xFFFFFF00; }
extern "C" void __fastcall Unexpected() { printf("unexpected virtual call\n"); exit(1); }
extern "C" void __fastcall OnItemAdded(void* self, int, long item, unsigned long quick, unsigned long silent) { CHECK(self == &g_self); Note("added:%ld,%ld,%ld", item, (unsigned char)quick, (unsigned char)silent, 0); }
#pragma comment(linker, "/alternatename:?IsHeroTitle@CTCInventoryItem@@SI_NJ@Z=@IsTitle@4")
#pragma comment(linker, "/alternatename:?GetInventoryCategory@CTCInventoryItem@@SIJJ@Z=@CategoryOf@4")
#pragma comment(linker, "/alternatename:?SetTitle@CTCHero@@QAEXJ@Z=@SetTitle@12")
#pragma comment(linker, "/alternatename:?AddItem@CCategory@NInventory@@QAE_NJ_NJJ@Z=@AddItem@24")
extern "C" unsigned long __fastcall Function(SInventory* self, int, long item, long count, unsigned long selected, unsigned long quick, long price, unsigned long silent);
#pragma comment(linker, "/alternatename:@Function@32=?AddItemToInventory@CTCInventoryBase@NInventory@@UAE_NJJ_N0J0@Z")
static void Run(bool selected, bool quick, bool silent, int expected, const char* log) { CHECK((unsigned char)Function(&g_self, 0, 1234, 5, selected, quick, 77, silent) == expected); EXPECT(log); }
int main()
{
    for (int i = 0; i < 90; ++i) g_table[i] = (void*)Unexpected; g_table[84] = (void*)OnItemAdded;
    g_self.VTable = g_table; g_self.Parent = &g_thing; g_self.First = g_categories; g_self.Last = g_categories + 3;
    g_taken = true; Run(true, false, false, 1, "add:1,77,5 added:1234,0,0 "); Run(false, true, false, 1, "add:0,77,5 added:1234,1,0 "); Run(false, false, true, 1, "add:0,77,5 added:1234,0,1 ");
    g_taken = false; Run(true, true, true, 0, "add:1,77,5 ");                  // the category does not take it: false and no event
    g_title = true; Run(true, true, true, 0, "");                              // a title, but the owner is no hero
    SEntry e[4] = { { 3, 0 }, { 0x29, g_hero }, { 0x2A, g_hero + 1 }, { 0x7FFF, g_hero + 3 } }; g_thing.First = e; g_thing.Last = g_thing.Capacity = e + 3;
    g_thing.Present[0x29 / 32] = 1 << (0x29 & 31); Run(true, true, true, 0, "title0:1234 ");                                                      // the title goes to the hero component; never true
    g_thing.Last = e + 2; Run(false, false, false, 0, "title0:1234 "); g_thing.Present[1] = ~g_thing.Present[1]; Run(false, false, false, 0, "");
    g_thing.Present[1] = 1 << (0x29 & 31); e[1].Type = 0x28; g_thing.Last = e + 3; Run(false, false, false, 0, "title3:1234 "); g_thing.Last = e + 2; Run(false, false, false, 0, "title1:1234 ");   // the bit without an entry: what stands at the end
    printf(g_fails ? "005bf32d_TEST FAIL\n" : "005bf32d_TEST PASS\n");
    return g_fails ? 1 : 0;
}
