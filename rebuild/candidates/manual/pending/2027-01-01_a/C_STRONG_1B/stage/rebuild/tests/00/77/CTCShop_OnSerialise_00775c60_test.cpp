// Behaviour test for 0x00775C60, on the row's own object: CTCShop::OnSerialise -- the base first; saving: only in the game, the stock in the order of its keys as three lists, then the four
// counters with their defaults; loading: the lists and the counters, then a new stock from the default items when there is at least one name. Every block is freed once, no string is left.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[16384], g_want[16384]; static void Add(char* to, const char* format, ...) { va_list v; va_start(v, format); vsprintf(to + strlen(to), format, v); va_end(v); strcat(to, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned long g_seed = 1; static int Roll(int n) { g_seed = g_seed * 214013 + 2531011; return (int)((g_seed >> 16) & 0x7fff) % n; }
// a tree node of the library: colour (1 black), parent, left, right, then the value; the head's parent is the root, its left and right the first and the last node
struct TNode { long Colour; TNode *Parent, *Left, *Right; long Key; };
static void Empty(TNode* head) { head->Colour = 0; head->Parent = 0; head->Left = head->Right = head; }
static void Insert(TNode* head, TNode* node)
{
    TNode *parent = head, *at = head->Parent; while (at) { parent = at; at = node->Key < at->Key ? at->Left : at->Right; }
    node->Parent = parent; node->Left = node->Right = 0; node->Colour = parent == head;
    if (parent == head) head->Parent = head->Left = head->Right = node; else if (node->Key < parent->Key) { parent->Left = node; if (head->Left == parent) head->Left = node; } else { parent->Right = node; if (head->Right == parent) head->Right = node; }
}
static int g_strings;                                                                                     // a string is its number; how many live

extern "C" void __fastcall Function(void* self, void*, void* context, bool in_game);
#pragma comment(linker, "/alternatename:@Function@16=?OnSerialise@CTCShop@@UAEXAAVCPersistContext@@_N@Z")
static char g_shop[0x60], g_old[0x60], g_context[0x40], g_manager; static TNode g_head; static bool g_inGame, g_saving; static int g_step;
struct TItem { float Quantity, Price, Max; long Period; float A, B, C; }; struct TStock { TNode Node; TItem Item; };
// what the program frees: each block that it got or made is given back once
static void* g_blocks[256]; static int g_blockCount, g_bad; static bool g_counting; static void Block(void* p) { if (p) g_blocks[g_blockCount++] = p; }
void __cdecl free(void* p) { if (!g_counting || !p) return; for (int i = 0; i < g_blockCount; ++i) if (g_blocks[i] == p) { g_blocks[i] = 0; return; } }      // other blocks (grown lists) are not followed
extern "C" void __fastcall BaseSerialise(void* self, void*, void* context, bool in_game) { CHECK(self == g_shop && context == g_context && in_game == g_inGame); Add(g_log, "base"); }
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_shop); return &g_manager; }
extern "C" void* __fastcall NameOfIndex(void* self, void*, long* out, long index) { CHECK(self == &g_manager); *out = index + 1000; return out; }
extern "C" { char g_table[16]; } extern "C" void* __fastcall TableString(void* self, void*, long* out, long position) { CHECK(self == g_table); *out = position + 1000; ++g_strings; return out; }
extern "C" void* __fastcall CopyString(long* self, void*, const long* from) { *self = *from; ++g_strings; return self; }
extern "C" void __fastcall EndString(long* self) { CHECK(*self >= 2000); --g_strings; *self = 0; }
static long g_indexOf[32]; static TItem g_default[32]; static bool g_hasDefault[32];
extern "C" long __fastcall IndexOfName(void* self, void*, const long* name) { CHECK(self == &g_manager && *name >= 2000 && *name < 2032); Add(g_log, "name%d", *name - 2000); return g_indexOf[*name - 2000]; }
extern "C" void* __fastcall FindDefault(void* self, void*, long index) { CHECK(self == g_shop && index > 0 && index < 32); return g_hasDefault[index] ? &g_default[index] : 0; }
extern "C" void __cdecl Rebalance(TNode* node, TNode*& root) { node->Colour = node == root; }              // the tree stays in order without it
static int g_count; static long g_names[16]; static float g_quantity[16], g_max[16]; static long g_counters[4];
extern "C" void __fastcall TransferStrings(void* self, void*, const char* name, long** list)
{
    CHECK(self == g_context && !strcmp(name, "StockItemDefsKeys") && g_step++ == 0); Add(g_log, "keys");
    if (g_saving) { CHECK(list[1] - list[0] == g_count); for (int i = 0; i < g_count; ++i) CHECK(list[0][i] == g_names[i]); Block(list[0]); }
    else { CHECK(!list[0] && !list[1] && !list[2]); if (g_count) { list[0] = (long*)malloc(g_count * 4 + 4); for (int i = 0; i < g_count; ++i) { list[0][i] = g_names[i]; ++g_strings; } list[1] = list[0] + g_count; list[2] = list[1] + 1; Block(list[0]); } }
}
extern "C" void __fastcall TransferFloats(void* self, void*, const char* name, float** list)
{
    const float* want = g_step == 1 ? g_quantity : g_max; CHECK(self == g_context && !strcmp(name, g_step == 1 ? "StockItemDefsQuantity" : "StockItemDefsMaxStock") && (g_step == 1 || g_step == 2)); ++g_step; Add(g_log, "floats");
    if (g_saving) { CHECK(list[1] - list[0] == g_count); for (int i = 0; i < g_count; ++i) CHECK(list[0][i] == want[i]); Block(list[0]); }
    else if (g_count) { list[0] = (float*)malloc(g_count * 4); memcpy(list[0], want, g_count * 4); list[1] = list[2] = list[0] + g_count; Block(list[0]); }
}
extern "C" void __fastcall TransferLong(void* self, void*, const char* name, long* value, const long* fallback)
{
    static const char* names[4] = { "DayLastChecked", "GoldDonated", "SpecialItem", "DaysSinceSpecialItemPlaced" }; static const int place[4] = { 0x48, 0x4C, 0x40, 0x44 }; int i = g_step++ - 3;
    CHECK(self == g_context && i >= 0 && i < 4 && !strcmp(name, names[i & 3]) && value == &At<long>(g_shop, place[i & 3]) && *fallback == (i == 2 ? -1 : 0)); Add(g_log, "long"); if (!g_saving) *value = g_counters[i & 3];
}
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=@BaseSerialise@16")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Manager@4")
#pragma comment(linker, "/alternatename:?GetDefNameFromGlobalIndex@CDefinitionManager@@QBE?AVCDefString@@J@Z=@NameOfIndex@16")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@TableString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@IndexOfName@12")
#pragma comment(linker, "/alternatename:?FindDefaultStockItem@CTCShop@@QBEPBVCShopItem@@J@Z=@FindDefault@12")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
#pragma comment(linker, "/alternatename:?TransferVector@CPersistContext@@QAEXPBDAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z=@TransferStrings@16")
#pragma comment(linker, "/alternatename:?TransferVector@CPersistContext@@QAEXPBDAAV?$vector@MV?$allocator@M@std@@@std@@@Z=@TransferFloats@16")
#pragma comment(linker, "/alternatename:?Transfer@CPersistContext@@QAEXPBDAAJABJ@Z=@TransferLong@20")
static void Walk(TNode* node, TItem* items, bool* has, int& count) { if (!node) return; Walk(node->Left, items, has, count); CHECK(node->Key > 0 && node->Key < 32 && !has[node->Key]); has[node->Key] = true; items[node->Key] = ((TStock*)node)->Item; ++count; Walk(node->Right, items, has, count); }
int main()
{
    int rebuilt = 0, saved = 0;
    for (int k = 0; k < 6000 && g_fails < 5; ++k) {
        int i, j, mode = Roll(5); g_saving = mode == 1 || mode == 3; g_inGame = Roll(4) != 0; g_step = g_blockCount = g_strings = 0; g_log[0] = g_want[0] = 0; memset(g_shop, 0x5A, sizeof g_shop); memset(g_context, 0x5A, sizeof g_context); At<int>(g_context, 0x18) = mode;
        for (i = 0; i < 32; ++i) { g_default[i].Quantity = (float)i; g_default[i].Price = i + 0.5f; g_default[i].Max = i + 100.0f; g_default[i].Period = i * 3; g_default[i].A = i + 0.25f; g_default[i].B = i + 7.0f; g_default[i].C = i + 9.0f; g_hasDefault[i] = Roll(5) != 0; g_indexOf[i] = Roll(8) ? 1 + Roll(31) : -Roll(2); }
        for (i = 0; i < 4; ++i) g_counters[i] = Roll(1000) - 500; Empty(&g_head); At<void*>(g_shop, 0x34) = &g_head; TItem items[32]; bool has[32]; memset(has, 0, sizeof has); int old = Roll(9), stock = 0;
        for (i = 0; i < old; ++i) { int key = 1 + Roll(31); if (has[key]) continue; has[key] = true; ++stock; TStock* s = (TStock*)malloc(sizeof(TStock)); s->Node.Key = key; items[key] = g_default[key]; items[key].Quantity = Roll(50) + 0.75f; items[key].Max = Roll(50) + 0.125f; s->Item = items[key]; Insert(&g_head, &s->Node); }
        At<int>(g_shop, 0x38) = stock; strcpy(g_want, "base "); g_count = 0;
        if (g_saving) { if (g_inGame) { for (i = 0; i < 32; ++i) if (has[i]) { g_names[g_count] = i + 2000; g_quantity[g_count] = items[i].Quantity; g_max[g_count++] = items[i].Max; } ++saved; } }
        else { g_count = Roll(3) ? Roll(13) : 0; for (i = 0; i < g_count; ++i) { g_names[i] = 2000 + Roll(32); g_quantity[i] = Roll(90) + 0.5f; g_max[i] = Roll(90) + 0.25f; } }
        if (!g_saving || g_inGame) strcat(g_want, "keys floats floats long long long long ");
        if (!g_saving && g_count) { ++rebuilt; for (TNode* n = g_head.Left; n != &g_head; ) { Block(n); if (n->Right) { n = n->Right; while (n->Left) n = n->Left; } else { TNode* p = n->Parent; while (n == p->Right && p != &g_head) { n = p; p = p->Parent; } n = p; } }
            memset(has, 0, sizeof has); stock = 0; for (i = 0; i < g_count; ++i) { Add(g_want, "name%d", g_names[i] - 2000); long x = g_indexOf[g_names[i] - 2000]; if (x > 0 && g_hasDefault[x]) { if (!has[x]) ++stock; has[x] = true; items[x] = g_default[x]; items[x].Quantity = g_quantity[i]; items[x].Max = g_max[i]; } } }
        memcpy(g_old, g_shop, sizeof g_old); At<int>(g_old, 0x38) = stock; if (!g_saving) { At<long>(g_old, 0x48) = g_counters[0]; At<long>(g_old, 0x4C) = g_counters[1]; At<long>(g_old, 0x40) = g_counters[2]; At<long>(g_old, 0x44) = g_counters[3]; }
        g_counting = true; Function(g_shop, 0, g_context, g_inGame); g_counting = false; if (strcmp(g_log, g_want)) { ++g_fails; printf("case %d: ran      %s\n   expected %s\n", k, g_log, g_want); }
        CHECK(g_strings == 0 && !memcmp(g_shop, g_old, sizeof g_shop)); for (i = 0; i < g_blockCount; ++i) CHECK(!g_blocks[i]);
        TItem now[32]; bool is[32]; memset(is, 0, sizeof is); int n = 0; Walk(g_head.Parent, now, is, n); CHECK(n == stock); for (j = 0; j < 32; ++j) CHECK(is[j] == has[j] && (!is[j] || !memcmp(&now[j], &items[j], sizeof(TItem))));
        if (stock) { TNode *first = g_head.Parent, *last = first; while (first->Left) first = first->Left; while (last->Right) last = last->Right; CHECK(g_head.Left == first && g_head.Right == last); } else CHECK(g_head.Left == &g_head && g_head.Right == &g_head && !g_head.Parent);
    }
    CHECK(rebuilt > 500 && saved > 500);
    printf(g_fails ? "00775c60_TEST FAIL\n" : "00775c60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
