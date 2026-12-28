// Behaviour test for 0x008ED1F0: CTCContainer::InsertItem(definition, name) -- puts an item in, and the owner is kept in the save game if the definition asks for it
// Room in the list or none, an owner that is kept already, all values of the byte with the flag; other holders or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, long number, const void* name);
#pragma comment(linker, "/alternatename:@Function@16=?InsertItem@CTCContainer@@QAEXJABVCCharString@@@Z")
static char g_self[0x20]; static void* g_manager[2]; static void* g_table[8]; static char g_base[0x80], g_def[2][0x120]; static long g_number; static bool g_known = true;
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall Delete(void* d) { Log(d == g_base ? "base-gone" : d == g_def[0] ? "def-gone" : "def2-gone"); }
static void SetDefinitions(long base, long def, long def2)            // what others hold of the three definitions; 0 = the row's own handle is the last
{
    for (int i = 0; i < 8; ++i) g_table[i] = (void*)Wrong; g_table[1] = (void*)Delete; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def);
    At<void*>(g_base, 0) = At<void*>(g_def[0], 0) = At<void*>(g_def[1], 0) = g_table; At<long>(g_base, 4) = base; At<long>(g_def[0], 4) = def; At<long>(g_def[1], 4) = def2;
}
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_known ? g_base : 0; if (g_known) ++At<long>(g_base, 4); return result; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
struct Text { const void* Chars; }; struct Item { long Number; Text Name; }; static Item g_items[3]; static char g_thing[4]; static Text g_name = { "name" }; static bool g_kept; static int g_texts;
extern "C" void* __fastcall CopyText(Text* self, void*, const Text* other) { self->Chars = other->Chars; ++g_texts; return self; }
extern "C" void __fastcall FreeText(Text* self) { CHECK(self->Chars == g_name.Chars); --g_texts; }
extern "C" void __fastcall Grow(void* list, void*, Item* at, const Item* item, const void*, unsigned int count, bool end) { CHECK(list == g_self + 0xC && at == At<Item*>(g_self, 0x10) && item->Number == g_number && item->Name.Chars == g_name.Chars && count == 1 && end); Log("grow"); }
extern "C" bool __fastcall IsKept(const void* thing) { CHECK(thing == g_thing); return g_kept; }
extern "C" void __fastcall Keep(void* thing, void*, bool on) { CHECK(thing == g_thing && on); Log("keep"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeText@4")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@IAEXPAU?$pair@JVCCharString@@@2@ABU32@ABU__false_type@2@I_N@Z=@Grow@28")
#pragma comment(linker, "/alternatename:?IsGameStatePersisted@CThing@@QBE_NXZ=@IsKept@4")
#pragma comment(linker, "/alternatename:?SetAsGameStatePersisted@CThing@@QAEX_N@Z=@Keep@12")
int main()
{
    for (int k = 0; k < 2048; ++k) {
        int base = k & 1, flags = k >> 3; bool full = (k & 4) != 0; g_kept = (k & 2) != 0; g_number = 0x40000 + k; g_texts = 0; SetDefinitions(base, 5, 5); g_base[0x42] = (char)flags; g_base[0x41] = g_base[0x43] = (char)~flags; memset(g_items, 0, sizeof g_items); At<void*>(g_self, 4) = g_thing; At<Item*>(g_self, 0xC) = g_items; At<Item*>(g_self, 0x10) = g_items + 1; At<Item*>(g_self, 0x14) = g_items + (full ? 1 : 3);
        char want[60]; sprintf(want, "%s%s%s", full ? "grow " : "", !g_kept && (flags & 2) ? "keep " : "", !g_kept && !base ? "base-gone " : ""); Function(g_self, 0, g_number, &g_name); EXPECT(want); CHECK(At<Item*>(g_self, 0x10) == g_items + (full ? 1 : 2) && g_items[1].Number == (full ? 0 : g_number) && g_items[1].Name.Chars == (full ? 0 : g_name.Chars) && !g_items[0].Number && !g_items[2].Number && g_texts == (full ? 0 : 1) && At<long>(g_base, 4) == base);
    }
    printf(g_fails ? "008ed1f0_TEST FAIL\n" : "008ed1f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
