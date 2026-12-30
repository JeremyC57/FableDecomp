// Links the row's object: CTCCombat::OnKnockDown. Expected: both timers of every ability of type 1 in CombatAbilities (+0x70) are -1 and no other ability changes; then the body reorienter of ParentCreature (+0x24) is set to true, and the creature's CTCSpecialAbilities, if it has one, cancels its mutex ability.
#include <cstdio>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { long color; Node* parent; Node* left; Node* right; long type; void* data; void* info; long repeat; long active; };
struct Entry { long type; void* component; };
struct Thing { char head[0x20]; unsigned long bits[9]; Entry* first; Entry* last; Entry* end; long rest[4]; };
struct Combat { long l[0x98 / 4]; };
static Node g_header, g_node[16]; static int g_used;
static void Insert(Combat& c, long type)
{
    Node* z = &g_node[g_used++]; Node* h = &g_header; Node* y = h; Node* x = h->parent;
    std::memset(z, 0, sizeof *z); z->type = type; z->data = (void*)0x11; z->info = (void*)0x22; z->repeat = 100 + g_used; z->active = 200 + g_used;
    while (x) { y = x; x = type < x->type ? x->left : x->right; }
    z->parent = y;
    if (y == h) h->parent = h->left = h->right = z;
    else if (type < y->type) { y->left = z; if (h->left == y) h->left = z; }
    else { y->right = z; if (h->right == y) h->right = z; }
    ++c.l[0x74 / 4];
}
static void Clear(Combat& c)
{
    std::memset(&c, 0x5A, sizeof c); std::memset(&g_header, 0, sizeof g_header); g_header.left = g_header.right = &g_header; g_used = 0;
    c.l[0x70 / 4] = (long)&g_header; c.l[0x74 / 4] = 0;
}
static void SetThing(Thing& t, Entry* e, int n)
{
    int i; std::memset(&t, 0, sizeof t); t.first = e; t.last = e + n; t.end = e + n; for (i = 0; i < n; ++i) t.bits[e[i].type >> 5] |= 1UL << (e[i].type & 31);
}
// Only the abilities of type 1 (COMBAT_ABILITY_DATA_BLOCK) are reset, and nothing else in a node changes.
static void CheckAbilities()
{
    for (int i = 0; i < g_used; ++i) {
        const Node& n = g_node[i]; bool block = n.type == 1;
        CHECK(n.repeat == (block ? -1 : 101 + i) && n.active == (block ? -1 : 201 + i) && n.data == (void*)0x11 && n.info == (void*)0x22);
    }
}
static const long g_sets[][8] = { { 2, 1, 1, 0, 3, 1, 1, 2 }, { 1, 0, 2, 1, 0, 1, 3, 1 }, { 0, 2, 3, 0, 2, 0, 3, 2 }, { 1, 1, 1, 1, 1, 1, 1, 1 }, { 3, 2, 1, 0, 1, 2, 3, 1 }, { 0, 0, 0, 0, 1, 0, 0, 0 } };
static const int g_all = sizeof g_sets / sizeof g_sets[0];
extern "C" void __fastcall Row(Combat* self);
#pragma comment(linker, "/alternatename:@Row@4=?OnKnockDown@CTCCombat@@QAEXXZ")
static int g_step, g_cancel; static Thing* g_creature; static void* g_abilities;
extern "C" void __fastcall Reorient(Thing* self, void*, long active) { CHECK(self == g_creature && (active & 0xFF) == 1 && g_step == 0); g_step = 1; CheckAbilities(); }
#pragma comment(linker, "/alternatename:?SetBodyReorienterActive@CThingCreatureBase@@QAEX_N@Z=@Reorient@12")
extern "C" void __fastcall Cancel(void* self) { CHECK(self == g_abilities && g_step == 1); ++g_cancel; }
#pragma comment(linker, "/alternatename:?CancelCurrentMutexAbility@CTCSpecialAbilities@@QAEXXZ=@Cancel@4")
int main()
{
    Combat self, copy; Thing creature; int s, k, m; char near_miss[8], abilities[8]; g_creature = &creature; g_abilities = abilities;
    for (s = 0; s < g_all; ++s) for (k = 0; k <= 8; ++k) for (m = 0; m < 3; ++m) {
        Entry entries[4]; int n = 0; entries[n].type = 0x30; entries[n++].component = near_miss; if (m == 1) { entries[n].type = 0xA7; entries[n++].component = abilities; } entries[n].type = 0xA8; entries[n++].component = near_miss;
        SetThing(creature, entries, m == 2 ? 1 : n); Clear(self); self.l[0x24 / 4] = (long)&creature; for (int i = 0; i < k; ++i) Insert(self, g_sets[s][i]);
        copy = self; g_step = 0; g_cancel = 0;
        Row(&self);
        CHECK(g_step == 1 && g_cancel == (m == 1) && !std::memcmp(&self, &copy, sizeof self)); CheckAbilities();
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007340b0_TEST PASS\n");
    return 0;
}
