// Behaviour test for 0x005B4771: CTCInventoryClothing::AddClothingMenuEntry(part, entry) -- puts the pair at the end of the list
// The list of the inventory is the one at +0x134; the vector function is a stand-in.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* inventory, void* edx, long part, void* entry);
#pragma comment(linker, "/alternatename:@Function@16=?AddClothingMenuEntry@CTCInventoryClothing@@QAEXW4EClothingSuitPart@@PAVCComponent@NUISystem@@@Z")
static char g_inventory[0x200], g_entry[4]; static int g_calls; static long g_part; static void* g_component;
extern "C" void __fastcall PushBack(void* list, void*, void* const* pair) { ++g_calls; CHECK(list == g_inventory + 0x134 && (long)pair[0] == g_part && pair[1] == g_component); }
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@std@@@2@@std@@QAEXABU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@2@@Z=@PushBack@12")
int main()
{
    char was[sizeof g_inventory]; memset(g_inventory, 0x5A, sizeof g_inventory); memcpy(was, g_inventory, sizeof was);
    for (g_part = -1; g_part < 12; ++g_part) for (int k = 0; k < 2; ++k) { g_component = k ? g_entry : 0; g_calls = 0; Function(g_inventory, 0, g_part, g_component); CHECK(g_calls == 1); }
    CHECK(!memcmp(was, g_inventory, sizeof was));
    printf(g_fails ? "005b4771_TEST FAIL\n" : "005b4771_TEST PASS\n");
    return g_fails ? 1 : 0;
}
