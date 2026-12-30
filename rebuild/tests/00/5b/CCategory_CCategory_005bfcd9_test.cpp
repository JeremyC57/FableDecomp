// Behaviour test for 0x005BFCD9 the constructor of NInventory::CCategory, linked with the row's object: an empty thing pointer, the definition (counted), the inventory, the index,
// nothing chosen (+0x20 = -1), one item place per slot of the definition (+0x40), then the definition argument is given back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x40]; static char g_def[0x60], g_inventory[4]; static char* g_model;
static bool Untouched(int from, int to) { for (int at = from; at < to; ++at) if (g_object[at] != 0x5a) return false; return true; }
extern "C" void* __fastcall MakePointer(void* self) { Word(self == g_object ? "pointer; " : "pointer?; "); Put(self, 0, (void*)0x11111111); return self; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" void __fastcall Resize(void* self, int, unsigned int n)
{
    Word(self == g_object + 8 && !AT(long, self, 0) && !AT(long, self, 4) && !AT(long, self, 8) ? "resize " : "resize? "); Number(n); Word("; ");
}
#pragma comment(linker, "/alternatename:?resize@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEXI@Z=@Resize@12")
extern "C" void* __fastcall FromThing(char* self, int, void* thing) { Word(thing ? "from?; " : "from nothing; "); g_model = self; return self; }
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@FromThing@12")
extern "C" void* __fastcall Assign(void* self, int, const void* from) { Word(self == g_object && from == g_model ? "assign; " : "assign?; "); return self; }
#pragma comment(linker, "/alternatename:??4?$CIntelligentPointer@VCThing@@@@QAEAAV0@ABV0@@Z=@Assign@12")
extern "C" void __fastcall DropPointer(void* self) { Word(self == g_model ? "drop; " : "drop?; "); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
static void __fastcall NoReferences(void* def) { Word(def == g_def ? "delete definition; " : "delete definition?; "); }
extern "C" const void* g_pointer[];
#pragma comment(linker, "/alternatename:_g_pointer=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void* __fastcall Make(void* self, int, void* def, void* inventory, long index);
#pragma comment(linker, "/alternatename:@Make@20=??0CCategory@NInventory@@QAE@V?$CDefPointer@$$CBVCInventoryCategoryDef@@@@PAVCTCInventoryBase@1@J@Z")

int main()
{
    static void* table[2] = { (void*)UnusedSlot, (void*)NoReferences };
    for (int round = 0; round < 2; ++round) {                 // the argument holds one count; the category takes one more: none is left over only when the count starts at 0
        memset(g_object, 0x5a, sizeof g_object); memset(g_def, 0x5a, sizeof g_def); Put(g_def, 0, (void*)table); Put(g_def, 4, round ? 0L : 1L); Put(g_def, 0x40, 9L); g_words[0] = 0; Dirty();
        CHECK(Make(g_object, 0, g_def, g_inventory, 12) == (void*)g_object);
        CHECK(strcmp(g_words, round ? "pointer; resize 9; from nothing; assign; drop; delete definition; " : "pointer; resize 9; from nothing; assign; drop; ") == 0);
        CHECK(AT(long, g_def, 4) == (round ? 0 : 1) && AT(const void*, g_object, 0) == (const void*)g_pointer);
        CHECK(AT(char*, g_object, 0x14) == g_def && AT(char*, g_object, 0x18) == g_inventory && AT(long, g_object, 0x1c) == 12 && AT(long, g_object, 0x20) == -1 && AT(long, g_object, 0x24) == 0 && g_object[0x28] == 0);
        CHECK(AT(long, g_object, 8) == 0 && AT(long, g_object, 0xc) == 0 && AT(long, g_object, 0x10) == 0 && Untouched(4, 8) && Untouched(0x29, 0x40));
    }
    puts("005bfcd9_TEST PASS");
    return 0;
}
