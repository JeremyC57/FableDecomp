// Links the row's object: CTCDivineWrath::CancelMove. Every creature of LastFrameCreaturesHit (+0x78), in the order of the keys, goes to ResetCreatureHitState as a
// pointer by value (the callee destroys it), then FinishMove. These two and the members of CBaseIntelligentPointer are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Ptr { void** Table; void* Item; };                            // CBaseIntelligentPointer: the table, the item
struct Vec { char *first, *last, *end; };
static int g_made = 0, g_set = 0, g_gone = 0, g_deleted = 0; static void* g_baseTable[4]; static const void* g_lastGone = 0;
extern "C" void* PointerTable[];
extern "C" Ptr* __fastcall BaseMake(Ptr* self, int) { ++g_made; self->Table = g_baseTable; self->Item = 0; return self; }
extern "C" void* __fastcall GetItem(const Ptr* self, int) { return self->Item; }
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { CHECK(self->Table == PointerTable); ++g_set; self->Item = item; }
extern "C" void __fastcall BaseGone(Ptr* self, int) { ++g_gone; g_lastGone = self; self->Table = 0; }
static void* Thing(int i) { return (void*)(0x1000 + i * 0x10); }
static bool Is(const Ptr& p, void* item) { return p.Table == PointerTable && p.Item == item; }
struct Node { long Colour; Node *Up, *Left, *Right; long Key; Ptr Creature; };
extern "C" void __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?CancelMove@CTCDivineWrath@@QAEXXZ")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:?ResetCreatureHitState@CTCDivineWrath@@AAEXV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z=@Reset@16")
#pragma comment(linker, "/alternatename:?FinishMove@CTCDivineWrath@@QAEXXZ=@Finish@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@")
static const void* g_self; static void* g_reset[16]; static int g_resets = 0, g_finished = 0;
extern "C" void __fastcall Reset(void* self, int, Ptr creature) { CHECK(self == g_self && creature.Table == PointerTable && g_finished == 0 && g_made == 2 * g_resets + 2 && g_gone == 2 * g_resets); g_reset[g_resets++] = creature.Item; BaseGone(&creature, 0); }
extern "C" void __fastcall Finish(void* self, int) { CHECK(self == g_self && g_made == g_gone); ++g_finished; }
static Node g_header, g_nodes[8];
static void Insert(int i, long key)                                  // a plain search tree, not balanced
{
    Node *n = g_nodes + i, *up = &g_header, *at = g_header.Up; bool left = true; n->Key = key; n->Left = n->Right = 0; n->Creature.Table = 0; n->Creature.Item = Thing(key);
    while (at) { up = at; left = key < at->Key; at = left ? at->Left : at->Right; }
    n->Up = up; if (up == &g_header) { g_header.Up = g_header.Left = g_header.Right = n; } else if (left) { up->Left = n; if (up == g_header.Left) g_header.Left = n; } else { up->Right = n; if (up == g_header.Right) g_header.Right = n; }
}
int main()
{
    static const int orders[6][6] = { { 0, 1, 2, 3, 4, 5 }, { 5, 4, 3, 2, 1, 0 }, { 3, 1, 5, 0, 2, 4 }, { 0, 5, 1, 4, 2, 3 }, { 2, 0, 1, 5, 3, 4 }, { 4, 0, 3, 1, 2, 5 } };
    int c, n, i; static unsigned long self[64]; g_self = self;
    for (c = 0; c < 6; ++c) for (n = 0; n <= 6; ++n) {
        int k, last = -1; std::memset(self, 0x5A, sizeof(self)); g_header.Colour = 0; g_header.Up = 0; g_header.Left = g_header.Right = &g_header; self[0x78 / 4] = (unsigned long)&g_header;
        for (i = 0; i < n; ++i) Insert(i, orders[c][i]);
        g_made = g_set = g_gone = g_resets = g_finished = 0; Row(self, 0);
        CHECK(g_resets == n && g_finished == 1 && g_made == 2 * n && g_set == 2 * n && g_gone == 2 * n);
        for (i = 0; i < n; ++i) { for (k = last + 1; k < 6; ++k) { int j; bool in = false; for (j = 0; j < n; ++j) in = in || orders[c][j] == k; if (in) break; } CHECK(g_reset[i] == Thing(k)); last = k; }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0078f820_TEST PASS\n");
    return 0;
}
